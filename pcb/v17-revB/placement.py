#!/usr/bin/env python3
"""Deterministic first-fit placement of the small THT parts.

Large/fixed parts (terminals, capacitors, ICs, module headers) are placed by
hand in hardware.FIXED.  Every other part is put on a 12 x 8.5 mm slot grid,
preferring the functional region of its group.  Wide 2 W resistors take two
adjacent slots.  The result is checked for overlapping silk/pad boxes.
"""
from __future__ import annotations

from hardware import (BOARD_W, BOARD_H, GROUP_REGIONS, Comp, move, net_pads)

SLOT_X0, SLOT_DX, SLOT_NX = 7.5, 10.0, 14
SLOT_Y0, SLOT_DY, SLOT_NY = 11.5, 8.0, 12

# Extra keep-outs: the BlackPill module body and the pin-label strips.
STATIC_OBSTACLES = [
    (45.6, 7.5, 66.5, 60.5),      # WeAct BlackPill F411CE module body
    (42.5, 7.5, 45.6, 60.5),      # J5 pin labels
    (66.5, 7.5, 73.0, 60.5),      # J4 pin labels
    (0.0, 0.0, BOARD_W, 5.6),     # title band
    (0.0, BOARD_H - 2.0, BOARD_W, BOARD_H),
]


def slot_center(i: int, j: int) -> tuple[float, float]:
    return SLOT_X0 + i * SLOT_DX, SLOT_Y0 + j * SLOT_DY


def slot_box(i: int, j: int, span: int = 1) -> tuple[float, float, float, float]:
    x, y = slot_center(i, j)
    w = SLOT_DX * span
    return (x - w / 2, y - SLOT_DY / 2, x - w / 2 + w, y + SLOT_DY / 2)


def overlap(a, b, tol=0.60) -> bool:
    return (min(a[2], b[2]) - max(a[0], b[0]) > tol and
            min(a[3], b[3]) - max(a[1], b[1]) > tol)


def span_of(c: Comp) -> int:
    w = c.bbox[2] - c.bbox[0]
    return 2 if w > 11.5 else 1


def pack_small(fixed: list[Comp], small: list[Comp], verbose=False) -> None:
    occupied: set[tuple[int, int]] = set()

    def occupy_box(box) -> None:
        for i in range(SLOT_NX):
            for j in range(SLOT_NY):
                if overlap(slot_box(i, j), box):
                    occupied.add((i, j))

    for c in fixed:
        occupy_box(c.bbox)
    for box in STATIC_OBSTACLES:
        occupy_box(box)

    order = {"HV": 0, "POWER": 1, "DRIVER": 2, "AFE": 3,
             "MCU": 4, "LINK": 5, "UI": 6}
    small.sort(key=lambda c: (order.get(c.group, 9), c.ref))

    for c in small:
        span = span_of(c)
        region = GROUP_REGIONS.get(c.group, GROUP_REGIONS["ANY"])
        candidates = []
        for j in range(SLOT_NY):
            for i in range(SLOT_NX - span + 1):
                x, y = slot_center(i, j)
                if span == 2:
                    x += SLOT_DX / 2
                if region[0] - 6 <= x <= region[2] + 6 and \
                   region[1] - 4 <= y <= region[3] + 4:
                    candidates.append((i, j, x, y, 0))
        # fallback: anywhere free on the board
        for j in range(SLOT_NY):
            for i in range(SLOT_NX - span + 1):
                x, y = slot_center(i, j)
                if span == 2:
                    x += SLOT_DX / 2
                candidates.append((i, j, x, y, 1))

        placed = False
        for i, j, x, y, fallback in candidates:
            if any((i + k, j) in occupied for k in range(span)):
                continue
            if x + (c.bbox[2] - c.x) > BOARD_W - 2.0 or \
               y + (c.bbox[3] - c.y) > BOARD_H - 2.0:
                continue
            move(c, x, y)
            for k in range(span):
                occupied.add((i + k, j))
            if verbose:
                print(f"  {c.ref:5s} -> ({x:6.1f},{y:5.1f}) "
                      f"{'FALLBACK' if fallback else ''}")
            placed = True
            break
        if not placed:
            raise RuntimeError(f"no free placement slot for {c.ref} ({c.value})")

    # Final geometric check (silk + pad boxes).
    allc = fixed + small
    clashes = []
    for n, a in enumerate(allc):
        for b in allc[n + 1:]:
            if overlap(a.bbox, b.bbox):
                clashes.append((a.ref, b.ref))
    if clashes:
        raise RuntimeError("placement box overlaps: " + ", ".join(f"{x}/{y}" for x, y in clashes))


def placement_report(comps: list[Comp]) -> list[str]:
    npads = sum(len(c.pads) for c in comps)
    singles = [n for n, pads in net_pads(comps).items() if len(pads) < 2]
    return [
        f"components: {len(comps)}  pads: {npads}  nets: {len(net_pads(comps))}",
        f"board: {BOARD_W:.0f} x {BOARD_H:.0f} mm, 2 layers, all THT",
        f"single-pad nets (off-board / intentionally open): {', '.join(singles) if singles else 'none'}",
    ]


if __name__ == "__main__":
    from hardware import build_components
    cs = build_components()
    print("\n".join(placement_report(cs)))
