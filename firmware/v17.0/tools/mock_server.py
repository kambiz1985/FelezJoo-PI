#!/usr/bin/env python3
"""Local mock of the ESP32 web API — preview the v17 Android UI without hardware.

Run:  python3 firmware/v17.0/tools/mock_server.py 8080
Then open http://localhost:8080 (or the Arena live preview URL).
"""
import json
import math
import sys
import time
from http.server import BaseHTTPRequestHandler, ThreadingHTTPServer
from pathlib import Path
from urllib.parse import urlparse, parse_qs

ROOT = Path(__file__).resolve().parents[1]
HTML = (ROOT / "app" / "index.html").read_bytes()

state = {"scan": False, "seq": 0, "points": [], "sens": 10, "mask": 15,
         # v17.4 display + audio (mirrors the firmware's runtime state)
         "panel": 0, "lcd": 1, "audio": 0, "vol": 6}

# name, w, h, full_layout  (same table as common/fj_display.h)
PANELS = [
    ("ST7789 172x320", 172, 320, True),
    ("ST7735 128x160", 128, 160, False),
    ("ST7789 128x160", 128, 160, False),
    ("ST7789 240x240", 240, 240, False),
    ("ILI9341 240x320", 240, 320, True),
]
t0 = time.time()


def telemetry():
    t = time.time() - t0
    hit = math.sin(t * 0.7) > 0.45
    sig = 70 + 30 * math.sin(t * 2.1) if hit else 9 + 3 * math.sin(t * 5)
    return {
        "t": int((time.time() - t0) * 1000),
        "strength": int(sig), "threshold": 24, "noise": 6, "baseline": 4,
        "id": 430 if hit else -1, "fe": 55 if hit else -1,
        "depth": int(16 + 7 * math.sin(t)) if hit else -1,
        "battery": 12400, "snr": int(115 if hit else 15),
        "cls": 3 if hit else 0, "flags": 4 if state["scan"] else 0,
        "sens": state["sens"], "speed": 5, "age": 0, "conf": 88 if hit else 14,
    }


def curve():
    t = time.time() - t0
    hit = math.sin(t * 0.7) > 0.45
    amp = 900 if hit else 130
    tau = 9 if hit else 4
    return {"samples": [int(20 + amp * math.exp(-i * 1.6 / tau) + 4 * math.sin(i + t))
                        for i in range(40)],
            "active": 1, "phase": int(t * 40) % 40}


def make_points():
    # A handful of new points per poll, like the real 20 Hz link.
    for _ in range(4):
        if not state["scan"] or len(state["points"]) >= 3000:
            break
        i = state["seq"]
        a = i * 0.11
        r = 12 + 5 * math.sin(a * 3)
        hit = math.sin(a * 2.1) > 0.45
        state["seq"] += 1
        state["points"].append({
            "s": state["seq"],
            "x": int(r * math.cos(a)), "y": int(r * math.sin(a)),
            "z": -int(16 + 8 * math.sin(a * 1.7)) if hit else -int(2 + 4 * abs(math.sin(a))),
            "a": int(180 + 90 * math.sin(a * 2)) if hit else int(10 * abs(math.sin(a * 5))),
            "id": 430 if hit else 100, "fe": 55 if hit else 200,
            "ang": int((a % (2 * math.pi)) * 573),
            "c": 3 if hit else 2, "q": 85 if hit else 20,
            "t": int((time.time() - t0) * 1000),
        })


class Handler(BaseHTTPRequestHandler):
    def log_message(self, *_):
        pass

    def send_json(self, obj):
        data = json.dumps(obj).encode()
        self.send_response(200)
        self.send_header("Content-Type", "application/json")
        self.send_header("Content-Length", str(len(data)))
        self.end_headers()
        self.wfile.write(data)

    def do_GET(self):
        u = urlparse(self.path)
        q = parse_qs(u.query)
        if u.path == "/":
            self.send_response(200)
            self.send_header("Content-Type", "text/html; charset=utf-8")
            self.send_header("Content-Length", str(len(HTML)))
            self.end_headers()
            self.wfile.write(HTML)
        elif u.path == "/manifest.webmanifest":
            self.send_json({"name": "FelezJoo PI v17", "start_url": "/", "display": "standalone"})
        elif u.path == "/api/state":
            make_points()
            self.send_json({"telemetry": telemetry(), "scan": len(state["points"]),
                            "curveAge": 0, "rssi": -45,
                            # v17.4: same shape the firmware emits, so the web
                            # app exercises the real display/audio code path
                            "display": {"panel": state["panel"],
                                        "name": PANELS[state["panel"]][0],
                                        "w": PANELS[state["panel"]][1],
                                        "h": PANELS[state["panel"]][2],
                                        "landscape": 1 if state["panel"] == 0 else 0,
                                        "layout": "full" if PANELS[state["panel"]][3] else "compact",
                                        "onboard_off": 0 if state["lcd"] else 1},
                            "audio": {"out": ("PIEZO", "BLE (no A2DP on C6)", "OFF")[state["audio"]],
                                      "vol": state["vol"], "muted": 0,
                                      "pending": 0, "ble": 0}})
        elif u.path == "/api/curve":
            self.send_json(curve())
        elif u.path == "/api/points":
            since = int(q.get("since", ["0"])[0])
            make_points()
            pts = [p for p in state["points"] if p["s"] > since]
            self.send_json({"points": pts[-400:], "last": state["seq"]})
        elif u.path == "/api/cmd":
            cmd = int(q.get("cmd", ["0"])[0])
            if cmd == 1:
                state["scan"] = True
            elif cmd in (2, 10):
                state["scan"] = False
                if cmd == 10:
                    state["points"] = []
                    state["seq"] = 0
            self.send_json({"ok": True})
        elif u.path == "/api/settings":
            state["sens"] = int(q.get("sens", ["10"])[0])
            state["mask"] = int(q.get("mask", ["15"])[0])
            # v17.4 display + audio, mirroring the firmware handlers
            if "panel" in q:
                p = int(q["panel"][0])
                if 0 <= p < len(PANELS):
                    state["panel"] = p
            if "lcd" in q:
                state["lcd"] = 1 if int(q["lcd"][0]) else 0
            if "audio" in q:
                a = int(q["audio"][0])
                if a in (0, 2):          # 1 = BLE, refused: C6 has no A2DP
                    state["audio"] = a
            if "vol" in q:
                state["vol"] = max(0, min(10, int(q["vol"][0])))
            self.send_json({"ok": True,
                            "display": {"panel": state["panel"], "lcd": state["lcd"]},
                            "audio": {"out": state["audio"], "vol": state["vol"]}})
        else:
            self.send_error(404)


if __name__ == "__main__":
    port = int(sys.argv[1]) if len(sys.argv) > 1 else 8080
    print(f"mock FelezJoo API on http://0.0.0.0:{port}")
    ThreadingHTTPServer(("0.0.0.0", port), Handler).serve_forever()
