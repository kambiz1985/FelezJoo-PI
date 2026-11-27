#!/usr/bin/env python3
"""Two-layer grid A* router for the v17 Rev.B board.

Home-fab rules: 0.60 mm signal / 0.90 mm power tracks, 0.40 mm clearance,
1.8 mm vias with 0.9 mm drill, no SMD, no blind/buried vias.  Both layers are
available to every net; a layer change costs 20 grid steps (one via).
"""
from __future__ import annotations

import heapq
import math
from collections import defaultdict

from hardware import BOARD_H, BOARD_W, Comp, net_pads

GRID = 0.5
COLS = int(BOARD_W / GRID)
ROWS = int(BOARD_H / GRID)
TRACK_R = 0.45
CLEARANCE = 0.40
VIA_D = 1.80
VIA_DRILL = 0.90

POWER_NETS = {"GND", "+5V", "+5V_ESP", "+3V3", "+3V3_A",
              "VBAT", "VBAT_IN", "VBAT_RAW"}
# GND is not routed with A*: it is a hatched copper mesh on B.Cu, which is
# both more realistic for a pulse detector and far kinder to home etching.
GND_PLANE = True
WIDE_NETS = POWER_NETS | {"SW", "SW_SENSE", "DRV_OUT", "TX_GATE_Q",
                          "BUZZ_OUT", "+5V"}


def track_width(net: str) -> float:
    return 0.90 if net in WIDE_NETS else 0.60


class Router:
    def __init__(self, comps: list[Comp]):
        self.comps = comps
        self.pads = [p for c in comps for p in c.pads]
        self.nets = net_pads(comps)
        self.names = sorted(self.nets)
        self.nid = {n: i + 1 for i, n in enumerate(self.names)}
        self.occ = [[set() for _ in range(COLS * ROWS)] for _ in range(2)]
        self.routes: dict[int, list[tuple]] = defaultdict(list)
        self.vias: list[tuple[float, float, int]] = []
        self.failed: list[str] = []
        self.stubs: list[tuple] = []
        self.plane: list[tuple[float, float, float, float]] = []
        self._mark_pads()

    @staticmethod
    def idx(x, y):
        return y * COLS + x

    @staticmethod
    def grid(x, y):
        return int(round(x / GRID)), int(round(y / GRID))

    def mark_disc(self, layer, cx, cy, radius, nid):
        rr = int(math.ceil(radius / GRID))
        for dy in range(-rr, rr + 1):
            for dx in range(-rr, rr + 1):
                x, y = cx + dx, cy + dy
                if 0 <= x < COLS and 0 <= y < ROWS and \
                        math.hypot(dx * GRID, dy * GRID) <= radius + 1e-9:
                    self.occ[layer][self.idx(x, y)].add(nid)

    def _mark_pads(self):
        for c in self.comps:
            for p in c.pads:
                gx, gy = self.grid(p.x, p.y)
                keep = p.dia / 2 + TRACK_R + CLEARANCE
                nid = self.nid.get(p.net, -1) if p.net != "NC" else -1
                self.mark_disc(0, gx, gy, keep, nid)
                self.mark_disc(1, gx, gy, keep, nid)

    def free(self, layer, x, y, nid, other_ok=False):
        if x < 2 or y < 2 or x >= COLS - 2 or y >= ROWS - 2:
            return False
        ids = self.occ[layer][self.idx(x, y)]
        if not ids:
            return True
        return all(v == nid or (other_ok and v == 0) for v in ids)

    def astar(self, start, goal, nid):
        sx, sy, sl = start
        gx, gy, gl = goal
        heap = [(abs(sx - gx) + abs(sy - gy), 0, sx, sy, sl)]
        best = {(sx, sy, sl): 0}
        prev = {}
        while heap:
            _, cost, x, y, layer = heapq.heappop(heap)
            if cost != best.get((x, y, layer)):
                continue
            if (x, y, layer) == (gx, gy, gl):
                path = [(x, y, layer)]
                while (x, y, layer) in prev:
                    x, y, layer = prev[(x, y, layer)]
                    path.append((x, y, layer))
                return path[::-1]
            for dx, dy in ((1, 0), (-1, 0), (0, 1), (0, -1)):
                nx, ny = x + dx, y + dy
                if not self.free(layer, nx, ny, nid):
                    continue
                nc = cost + 1
                if nc < best.get((nx, ny, layer), 1 << 30):
                    best[(nx, ny, layer)] = nc
                    prev[(nx, ny, layer)] = (x, y, layer)
                    heapq.heappush(heap, (nc + abs(nx - gx) + abs(ny - gy),
                                          nc, nx, ny, layer))
            if self.free(0, x, y, nid) and self.free(1, x, y, nid):
                nl = 1 - layer
                nc = cost + 20
                if nc < best.get((x, y, nl), 1 << 30):
                    best[(x, y, nl)] = nc
                    prev[(x, y, nl)] = (x, y, layer)
                    heapq.heappush(heap, (nc + abs(x - gx) + abs(y - gy),
                                          nc, x, y, nl))
        return None

    def commit(self, path, nid, netname):
        if len(path) < 2:
            return
        w = track_width(netname)
        run = path[0]
        prev_layer = path[0][2]
        last = path[0]
        for node in path[1:]:
            x, y, layer = node
            if layer != prev_layer:
                vx, vy = last[0] * GRID, last[1] * GRID
                self.vias.append((vx, vy, nid))
                self.mark_disc(0, last[0], last[1], VIA_D / 2 + TRACK_R + CLEARANCE, nid)
                self.mark_disc(1, last[0], last[1], VIA_D / 2 + TRACK_R + CLEARANCE, nid)
                if run[0] != last[0] or run[1] != last[1]:
                    self.routes[nid].append((run[0] * GRID, run[1] * GRID,
                                             vx, vy, prev_layer, w))
                run = node
                prev_layer = layer
            last = node
            self.mark_disc(layer, x, y, TRACK_R + CLEARANCE / 2, nid)
        if run[0] != last[0] or run[1] != last[1]:
            self.routes[nid].append((run[0] * GRID, run[1] * GRID,
                                     last[0] * GRID, last[1] * GRID,
                                     prev_layer, w))

    # ------------------------------------------------------------------
    # Ground: a hatched B.Cu mesh with real 0.4 mm clearances
    # ------------------------------------------------------------------
    def _plane_obstacles(self):
        obs = []
        for c in self.comps:
            for p in c.pads:
                if p.net not in ("GND", "NC"):
                    obs.append((p.x, p.y, p.dia / 2 + TRACK_R + CLEARANCE))
        for vx, vy, nid in self.vias:
            obs.append((vx, vy, VIA_D / 2 + TRACK_R + CLEARANCE))
        for nid, segs in self.routes.items():
            for x1, y1, x2, y2, lay, w in segs:
                if lay != 1:                     # only B.Cu needs a hole
                    continue
                length = math.hypot(x2 - x1, y2 - y1)
                n = max(1, int(length / GRID))
                for i in range(n + 1):
                    t = i / n
                    obs.append((x1 + (x2 - x1) * t, y1 + (y2 - y1) * t,
                                w / 2 + CLEARANCE))
        return obs

    @staticmethod
    def _forbidden(obs, coord, axis, lo, hi):
        """Merged forbidden intervals along a horizontal/vertical scanline."""
        iv = []
        for ox, oy, r in obs:
            d = abs(coord - (oy if axis == "x" else ox))
            if d >= r:
                continue
            c = ox if axis == "x" else oy
            half = math.sqrt(max(0.0, r * r - d * d))
            iv.append((max(lo, c - half), min(hi, c + half)))
        iv.sort()
        merged = []
        for a, b in iv:
            if b <= a:
                continue
            if merged and a <= merged[-1][1] + 1e-6:
                merged[-1] = (merged[-1][0], max(merged[-1][1], b))
            else:
                merged.append((a, b))
        return merged

    @staticmethod
    def _free_parts(lo, hi, forbidden, min_len=2.0):
        out, cursor = [], lo
        for a, b in forbidden:
            if a - cursor >= min_len:
                out.append((cursor, a))
            cursor = max(cursor, b)
        if hi - cursor >= min_len:
            out.append((cursor, hi))
        return out

    def build_ground_mesh(self):
        obs = self._plane_obstacles()
        H: list[tuple[float, float, float, float]] = []
        ys = [2.0 + 2.0 * i for i in range(int((BOARD_H - 4.0) / 2.0) + 1)]
        for y in ys:
            forb = self._forbidden(obs, y, "x", 1.5, BOARD_W - 1.5)
            for a, b in self._free_parts(1.5, BOARD_W - 1.5, forb):
                H.append((a, y, b, y))
        V: list[tuple[float, float, float, float]] = []
        for x in [7.0 + 12.0 * i for i in range(int((BOARD_W - 10.0) / 12.0) + 1)]:
            forb = self._forbidden(obs, x, "y", 1.5, BOARD_H - 1.5)
            for a, b in self._free_parts(1.5, BOARD_H - 1.5, forb):
                V.append((x, a, x, b))
        # short spokes from every GND pad down/up to the nearest mesh line
        spokes = []
        for c in self.comps:
            for p in c.pads:
                if p.net != "GND":
                    continue
                covers = [seg for seg in H if abs(seg[1] - p.y) <= 14.0 and
                          seg[0] + 0.4 <= p.x <= seg[2] - 0.4]
                covers.sort(key=lambda s: abs(s[1] - p.y))
                for seg in covers[:6]:
                    y = seg[1]
                    if abs(y - p.y) < 1.2:
                        break                    # pad already touches the strip
                    n = max(1, int(abs(y - p.y) / 0.5))
                    blocked = False
                    for k in range(n + 1):
                        yy = p.y + (y - p.y) * k / n
                        if any(math.hypot(p.x - ox, yy - oy) < r - 0.05
                               for ox, oy, r in obs if abs(p.x - ox) < r):
                            blocked = True
                            break
                    if not blocked:
                        spokes.append((p.x, p.y, p.x, y))
                        break
        self.plane = H + V + spokes
        return self

    def run(self):
        # Signals first (they need the escape corridors around the 20-pin
        # headers), then power nets.  GND becomes a B.Cu copper mesh.
        order = [n for n in self.names if n not in POWER_NETS]
        order += [n for n in self.names if n in POWER_NETS and
                  not (GND_PLANE and n == "GND")]
        for name in order:
            nid = self.nid[name]
            endpoints = [p for c, p in self.nets[name]]
            if len(endpoints) < 2:
                continue
            connected = [endpoints[0]]
            remaining = endpoints[1:]
            while remaining:
                remaining.sort(key=lambda p: min(
                    math.hypot(p.x - q.x, p.y - q.y) for q in connected))
                target = remaining.pop(0)
                tg = self.grid(target.x, target.y)
                lay = 1 if name == "GND" else 0
                best_path, best_len = None, 1 << 30
                for src in connected[:8]:
                    sg = self.grid(src.x, src.y)
                    path = self.astar((sg[0], sg[1], lay), (tg[0], tg[1], lay), nid)
                    if path and len(path) < best_len:
                        best_path, best_len = path, len(path)
                if best_path is None:
                    self.failed.append(name)
                    continue
                self.commit(best_path, nid, name)
                connected.append(target)
        if GND_PLANE and "GND" in self.names:
            self.build_ground_mesh()
        # exact pad centre -> grid node stubs (pads are THT, so F.Cu is fine)
        seen = set()
        for c in self.comps:
            for p in c.pads:
                if p.net == "NC" or p.net not in self.nid:
                    continue
                gx, gy = self.grid(p.x, p.y)
                key = (round(p.x, 3), round(p.y, 3), gx, gy)
                if key in seen:
                    continue
                seen.add(key)
                if abs(p.x - gx * GRID) > 1e-6 or abs(p.y - gy * GRID) > 1e-6:
                    self.stubs.append((p.x, p.y, gx * GRID, gy * GRID,
                                       0, track_width(p.net),
                                       self.nid[p.net]))
        return self

    @property
    def segments(self):
        return sum(len(v) for v in self.routes.values()) + len(self.stubs)
