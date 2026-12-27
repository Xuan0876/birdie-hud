// Birdie — HUD overlay for MSFS 2024. Copyright (C) 2026 Naux. GPL-3.0-only (+ §7(b) attribution, see NOTICE).
#include "core/runway.h"

#include <algorithm>
#include <cmath>
#include <cstdio>

#include "core/geo.h"

namespace birdie {

// TRUE_SLOPE: deg, + = rising along the primary (lower-numbered) direction. Checked on LOWI 08/26 (2026-11-07).
constexpr double kSlopeSign = 1.0;

Runway make_runway(std::string icao, double lat, double lon, double alt_m, double hdg, double length, double width,
                   std::string name, double slope, double thr_m) {
  Runway r;
  r.icao = std::move(icao);
  r.lat = lat;
  r.lon = lon;
  r.alt_m = alt_m;
  r.hdg = pymod(hdg, 360.0);
  r.length = length;
  r.width = width;
  r.thr_m = (std::isfinite(thr_m) && thr_m > 0.0 && thr_m < length - 100.0) ? thr_m : 0.0;
  r.name = std::move(name);
  r.slope = slope;
  r.facility_alt_m = alt_m;
  return r;
}

bool anchor_from_ground(Runway& rw, double lat, double lon, double ground_m) {
  if (!std::isfinite(ground_m)) return false;
  const Vec2 en = enu(rw.lat, rw.lon, lat, lon);
  const double h = rad(rw.hdg);
  const double along = en.x * std::sin(h) + en.y * std::cos(h);
  const double cross_ = en.x * std::cos(h) - en.y * std::sin(h);
  if (std::abs(along) > rw.length / 2 || std::abs(cross_) > rw.width / 2) return false;
  const double centre = ground_m - along * std::tan(rad(rw.slope));
  // first reading: take it; then follow gently (the real surface is not a perfect plane; called at 2 Hz -> ~1.5 s)
  rw.alt_m = rw.anchored ? rw.alt_m + 0.3 * (centre - rw.alt_m) : centre;
  rw.anchored = true;
  rw.alt_src = 4;  // kAltGround
  return true;
}

std::array<Runway::Corner, 4> Runway::corners() const {
  const double h = rad(hdg);
  const Vec2 u{std::sin(h), std::cos(h)};   // along, east/north
  const Vec2 r{std::cos(h), -std::sin(h)};  // right
  // Near edge sits at the landing threshold (displaced inward by thr_m); far edge is the physical stop end.
  const double a_near = thr_m - 0.5 * length;
  const double a_far = 0.5 * length;
  const double as[4] = {a_near, a_near, a_far, a_far};
  static constexpr double kS[4] = {-0.5, 0.5, 0.5, -0.5};
  // Sloped runway: alt_m is the physical centre; the far end is higher when slope > 0 (uphill in this landing
  // direction). (With slope 0 and thr_m 0, identical to the Python reference.)
  const double rise_per_m = std::tan(rad(slope));
  std::array<Corner, 4> out{};
  for (int i = 0; i < 4; ++i) {
    const double a = as[i], s = kS[i];
    const double e = u.x * a + r.x * s * width;
    const double n = u.y * a + r.y * s * width;
    const Vec2 ll = offset_latlon(lat, lon, e, n);
    out[i] = {ll.x, ll.y, alt_m + a * rise_per_m};
  }
  return out;
}

std::array<Runway::Corner, 4> Runway::patch(double a0, double a1, double r0, double r1) const {
  const double h = rad(hdg);
  const Vec2 u{std::sin(h), std::cos(h)};   // along, east/north
  const Vec2 r{std::cos(h), -std::sin(h)};  // right
  const double rise_per_m = std::tan(rad(slope));
  const double as[4] = {a0, a0, a1, a1}, rs[4] = {r0, r1, r1, r0};
  std::array<Corner, 4> out{};
  for (int i = 0; i < 4; ++i) {
    const double a = thr_m + as[i] - 0.5 * length;  // from the physical centre
    const Vec2 ll = offset_latlon(lat, lon, u.x * a + r.x * rs[i], u.y * a + r.y * rs[i]);
    out[i] = {ll.x, ll.y, alt_m + a * rise_per_m};
  }
  return out;
}

Runway::Corner Runway::point(double along, double right, bool follow_slope) const {
  const double h = rad(hdg);
  const Vec2 u{std::sin(h), std::cos(h)};
  const Vec2 r{std::cos(h), -std::sin(h)};
  const double a = thr_m + along - 0.5 * length;  // from the physical centre
  const Vec2 ll = offset_latlon(lat, lon, u.x * a + r.x * right, u.y * a + r.y * right);
  const double rise_per_m = std::tan(rad(slope));
  const double a_elev = follow_slope ? a : std::max(a, -0.5 * length);
  const double alt = alt_m + a_elev * rise_per_m;
  return {ll.x, ll.y, alt};
}

RunwayAlign runway_alignment(const Runway& rw, double lat, double lon) {
  const Vec2 en = enu(rw.lat, rw.lon, lat, lon);
  const double h = rad(rw.hdg);
  const double along = en.x * std::sin(h) + en.y * std::cos(h);
  const double cross = en.x * std::cos(h) - en.y * std::sin(h);
  // Distance ahead of the landing threshold (displaced inward by thr_m from the physical near end).
  const double dist_thr = -along - 0.5 * rw.length + rw.thr_m;
  const double half_w = std::max(7.5, 0.5 * rw.width);
  const double dist_ant = std::max(300.0, 0.5 * rw.length - along + 300.0);
  const double angle_dot = std::max(half_w, dist_ant * std::tan(rad(0.8)));
  constexpr double kBlendM = 2800.0;  // ~1.5 NM smooth transition into runway-width scaling
  const double t = std::clamp(dist_thr / kBlendM, 0.0, 1.0);
  const double s = t * t * (3.0 - 2.0 * t);
  const double one_dot = half_w + s * (angle_dot - half_w);
  return {dist_thr, cross, one_dot, -cross / one_dot};
}

TouchdownMarks touchdown_marks(const Runway& rw, bool faa) {
  TouchdownMarks m;
  const double L = rw.lda(), half_w = 0.5 * rw.width;
  if (L < 300 || rw.width < 10) return m;
  constexpr double ft = 0.3048;
  m.zone_end_m = std::min(faa ? 3000 * ft : 900.0, L / 3.0);
  // stripes sit symmetric about the centreline: inner edges `gap` apart, never past the runway edge
  auto pair = [&](double a0, double len, double gap, double w, std::vector<PatchM>& out) {
    gap = std::min(gap, 2 * half_w - 2 * w - 2);
    if (gap < 2) return;
    out.push_back({a0, a0 + len, -0.5 * gap - w, -0.5 * gap});
    out.push_back({a0, a0 + len, 0.5 * gap, 0.5 * gap + w});
  };
  if (faa) {
    // aiming point: 150 ft x 30 ft, 1,020 ft in, inner edges 72 ft apart on a 150 ft runway (less when narrower)
    const double gap = std::min(72 * ft, 0.48 * rw.width);
    if (L >= 4200 * ft) pair(1020 * ft, 150 * ft, gap, 30 * ft, m.aim);
    else pair(std::min(1020 * ft, L / 4), 100 * ft, gap, 20 * ft, m.aim);
    // touchdown zone bars: 75 ft x 6 ft, 5 ft apart, every 500 ft (none at 1,000 ft: the aiming point)
    const int groups[] = {3, 0, 2, 2, 1, 1};
    for (int k = 0; k < 6; ++k) {
      const double a = (k + 1) * 500 * ft;
      if (!groups[k] || a + 75 * ft > m.zone_end_m + 1) continue;
      for (int b = 0; b < groups[k]; ++b) {
        const double inner = 0.5 * gap + b * 11 * ft;  // 6 ft bar + 5 ft space
        if (inner + 6 * ft > half_w - 1) break;
        m.bars.push_back({a, a + 75 * ft, -inner - 6 * ft, -inner});
        m.bars.push_back({a, a + 75 * ft, inner, inner + 6 * ft});
      }
    }
    return m;
  }
  // ICAO Annex 14, Table 5-1 (aiming point) and 5.2.6 (touchdown zone)
  double aim_at, len, w, gap;
  if (L < 800) aim_at = 150, len = 30, w = 4, gap = 6;
  else if (L < 1200) aim_at = 250, len = 30, w = 6, gap = 9;
  else if (L < 2400) aim_at = 300, len = 45, w = 6, gap = 18;
  else aim_at = 400, len = 50, w = 8, gap = 20;
  pair(aim_at, len, gap, w, m.aim);
  const int npairs = L < 900 ? 1 : L < 1200 ? 2 : L < 1500 ? 3 : L < 2400 ? 4 : 6;
  const int stripes[] = {3, 3, 2, 2, 1, 1};  // pattern A: three, then two, then one stripe each side
  int placed = 0;
  for (int k = 1; placed < npairs && k <= 8; ++k) {
    const double a = 150.0 * k;
    if (std::abs(a - aim_at) < 50 + len) continue;  // no pair at (or within 50 m of) the aiming point
    if (a + 22.5 > L / 2) break;
    const int n = stripes[std::min(placed, 5)];
    for (int b = 0; b < n; ++b) {
      const double inner = 0.5 * gap + b * 4.5;  // 3 m stripes, 1.5 m apart
      if (inner + 3 > half_w - 1) break;
      m.bars.push_back({a, a + 22.5, -inner - 3, -inner});
      m.bars.push_back({a, a + 22.5, inner, inner + 3});
    }
    ++placed;
  }
  return m;
}

std::string runway_name(int num, int des) {
  static const char* kDesig[] = {"", "L", "R", "C", "W", "A", "B"};
  char buf[32];
  if (num >= 1 && num <= 36) {
    std::snprintf(buf, sizeof buf, "%02d%s", num, (des >= 0 && des <= 6) ? kDesig[des] : "");
  } else {
    std::snprintf(buf, sizeof buf, "#%d", num);
  }
  return buf;
}

std::vector<Runway> ends_from_record(const std::string& icao, const RunwayRecord& r) {
  const double hdg = r.heading, length = r.length, width = r.width;
  if (!(r.lat >= -90 && r.lat <= 90 && r.lon >= -180 && r.lon <= 180 && hdg >= 0 && hdg <= 360.5 && length > 100 &&
        length < 7000 && width > 5 && width < 150))
    return {};
  const double slope = r.true_slope;
  const double s = (std::isfinite(slope) && std::abs(slope) < 20) ? kSlopeSign * slope : 0.0;
  return {make_runway(icao, r.lat, r.lon, r.alt_m, hdg, length, width,
                      runway_name(r.primary_number, r.primary_designator), s, r.primary_thr_m),
          make_runway(icao, r.lat, r.lon, r.alt_m, hdg + 180, length, width,
                      runway_name(r.secondary_number, r.secondary_designator), -s, r.secondary_thr_m)};
}

std::vector<RunwayRecord> filter_vhhx_overlays(const std::string& icao, const std::vector<RunwayRecord>& records,
                                               int* dropped) {
  if (dropped) *dropped = 0;
  if (icao != "VHHX" || records.size() <= 1) return records;
  const bool has_main = std::any_of(records.begin(), records.end(), [](const RunwayRecord& r) {
    return r.primary_designator == 0 && r.secondary_designator == 0 && r.length > 1000.0f;
  });
  if (!has_main) return records;
  std::vector<RunwayRecord> out;
  out.reserve(records.size());
  for (const auto& r : records) {
    if (r.primary_designator == 0 && r.secondary_designator == 0) {
      out.push_back(r);
    } else if (dropped) {
      ++(*dropped);
    }
  }
  return out;
}

const Runway* pick_runway(const std::vector<const Runway*>& ends, double lat, double lon, double trk,
                          const Runway* current, double max_dist) {
  struct Eval {
    double score = 0;
    double cross = 0;
    bool on_pavement = false;
  };
  auto eval = [&](const Runway& rw, Eval& out) {
    const Vec2 en = enu(rw.lat, rw.lon, lat, lon);  // aircraft relative to the runway centre
    const double h = rad(rw.hdg);
    const double along = en.x * std::sin(h) + en.y * std::cos(h);  // negative = before the centre
    const double cross_ = en.x * std::cos(h) - en.y * std::sin(h);
    const double dang = std::abs(pymod(trk - rw.hdg + 180, 360.0) - 180);
    if (dang > 30 || along > rw.length / 2 || -along - rw.length / 2 > max_dist || std::abs(cross_) > 3000)
      return false;
    out.score = std::abs(cross_) + 60 * dang;
    out.cross = cross_;
    out.on_pavement = std::abs(along) <= rw.length / 2 && std::abs(cross_) <= rw.width / 2;
    return true;
  };
  Eval ev{}, cur_ev{}, best_ev{};
  const bool keep = current && eval(*current, cur_ev);
  const Runway* best = nullptr;
  for (const Runway* rw : ends) {
    if (rw && eval(*rw, ev) && (!best || ev.score < best_ev.score)) {
      best = rw;
      best_ev = ev;
    }
  }
  if (!keep || !best || best == current) return keep ? current : best;
  // Already on the candidate's pavement (and not on the current one's): switch right away if it scores better.
  if (best_ev.on_pavement && !cur_ev.on_pavement && best_ev.score < cur_ev.score) return best;
  // The current one stays unless another lines up clearly better. (ZULS 10L/10R: intercepting from the side picked 10L
  // and never let go.) The margin caps at 120 m (or 2 deg of heading) for wide parallels and scales down with the
  // pair's separation at the aircraft so close parallels (EGKA 02/02R, 52 m apart) still switch once lined up.
  constexpr double kMaxSwitch = 120.0;
  constexpr double kMinSwitch = 15.0;
  const double dhdg = std::abs(pymod(best->hdg - current->hdg + 180, 360.0) - 180);
  const double sep = std::abs(cur_ev.cross - best_ev.cross) + 60.0 * dhdg;
  const double margin = std::clamp(0.35 * sep, kMinSwitch, kMaxSwitch);
  if (best_ev.score > cur_ev.score - margin) return current;
  return best;
}

Vec3 world_point_cam(const Runway::Corner& pt, double lat0, double lon0, const Vec3& cam_pos, const Mat3& R) {
  const Vec2 en = enu(lat0, lon0, pt.lat, pt.lon);
  const double up = pt.alt_m - (en.x * en.x + en.y * en.y) / (2 * kEarthRadius);
  return R.tmul(Vec3{en.x, en.y, up} - cam_pos);
}

std::vector<Vec3> world_points_cam(const std::array<Runway::Corner, 4>& pts, double lat0, double lon0,
                                   const Vec3& cam_pos, const Mat3& R) {
  std::vector<Vec3> out;
  out.reserve(pts.size());
  for (const auto& p : pts) out.push_back(world_point_cam(p, lat0, lon0, cam_pos, R));
  return out;
}

std::optional<std::pair<Vec3, Vec3>> clip_segment_near(const Vec3& a, const Vec3& b, double near_z) {
  const bool ina = a.z >= near_z, inb = b.z >= near_z;
  if (!ina && !inb) return std::nullopt;
  if (ina && inb) return std::make_pair(a, b);
  const double t = (near_z - a.z) / (b.z - a.z);
  const Vec3 c = a + t * (b - a);
  return ina ? std::make_pair(a, c) : std::make_pair(c, b);
}

std::vector<Vec3> clip_near(const std::vector<Vec3>& poly, double near_z) {
  std::vector<Vec3> out;
  const size_t n = poly.size();
  for (size_t i = 0; i < n; ++i) {
    const Vec3& a = poly[i];
    const Vec3& b = poly[(i + 1) % n];
    const bool ina = a.z >= near_z, inb = b.z >= near_z;
    if (ina) out.push_back(a);
    if (ina != inb) {
      const double t = (near_z - a.z) / (b.z - a.z);
      out.push_back(a + t * (b - a));
    }
  }
  return out;
}

std::vector<Polyline> clip_segments_outside(const Polyline& polyline, const Polyline& P) {
  if (P.size() < 3 || polyline.size() < 2) return {polyline};
  double lx0 = polyline[0].x, lx1 = lx0, ly0 = polyline[0].y, ly1 = ly0;
  for (const Vec2& q : polyline) {
    lx0 = std::min(lx0, q.x), lx1 = std::max(lx1, q.x);
    ly0 = std::min(ly0, q.y), ly1 = std::max(ly1, q.y);
  }
  double px0 = P[0].x, px1 = px0, py0 = P[0].y, py1 = py0;
  for (const Vec2& q : P) {
    px0 = std::min(px0, q.x), px1 = std::max(px1, q.x);
    py0 = std::min(py0, q.y), py1 = std::max(py1, q.y);
  }
  if (lx1 < px0 || lx0 > px1 || ly1 < py0 || ly0 > py1) return {polyline};  // bounding boxes do not touch

  const size_t n = P.size();
  double area = 0;  // Python sum() starts at int 0 and adds left to right
  for (size_t i = 0; i < n; ++i) area += P[i].x * P[(i + 1) % n].y - P[(i + 1) % n].x * P[i].y;
  const double sign = area > 0 ? 1.0 : -1.0;

  std::vector<Polyline> pieces;
  Polyline cur;
  for (size_t k = 0; k + 1 < polyline.size(); ++k) {
    const Vec2 a = polyline[k], b = polyline[k + 1];
    const Vec2 d = b - a;
    double t0 = 0.0, t1 = 1.0;
    bool inside_possible = true;
    for (size_t i = 0; i < n; ++i) {
      const Vec2 p = P[i], q = P[(i + 1) % n];
      const Vec2 e = q - p;
      const Vec2 nrm{sign * -e.y, sign * e.x};  // inward normal
      const Vec2 ap = a - p;
      const double num = nrm.x * ap.x + nrm.y * ap.y;
      const double den = nrm.x * d.x + nrm.y * d.y;
      if (std::abs(den) < 1e-12) {
        if (num < 0) {
          inside_possible = false;
          break;
        }
        continue;
      }
      const double t = -num / den;
      if (den > 0) t0 = std::max(t0, t);
      else t1 = std::min(t1, t);
      if (t0 > t1) {
        inside_possible = false;
        break;
      }
    }
    if (!inside_possible || t1 <= t0) {
      if (cur.empty()) cur.push_back(a);
      cur.push_back(b);
      continue;
    }
    if (t0 > 0) {
      if (cur.empty()) cur.push_back(a);
      cur.push_back(a + t0 * d);
    }
    if (cur.size() > 1) pieces.push_back(cur);
    cur.clear();
    if (t1 < 1) cur = {a + t1 * d, b};
  }
  if (cur.size() > 1) pieces.push_back(cur);
  return pieces;
}

}  // namespace birdie
