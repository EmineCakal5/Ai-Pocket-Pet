"""Read one connected S3 diagnostic stream without toggling GPIOs or flashing."""
import re
import time
import unittest

import serial
from serial.tools.list_ports import comports


class DiagnosticsTest(unittest.TestCase):
    def test_usb_report(self):
        ports = [p.device for p in comports() if (p.vid, p.pid) == (0x303A, 0x1001)]
        self.assertEqual(len(ports), 1, "Connect exactly one USB Serial/JTAG board")
        stream = serial.Serial(None, 115200, timeout=0.25)
        stream.dtr = stream.rts = False
        stream.port = ports[0]
        stream.open()
        data = bytearray()
        with stream:
            end = time.monotonic() + 19
            while time.monotonic() < end:
                data.extend(stream.read(stream.in_waiting or 1))

        log = data.decode(errors="replace")
        self.assertNotIn("[FAIL]", log)
        self.assertNotIn("System Status : ERROR", log)
        for check in ("CPU configuration", "Flash configuration", "PSRAM initialization",
                      "PSRAM capacity", "PSRAM allocation (4096 bytes)", "PSRAM read/write test"):
            self.assertIn("[PASS] " + check, log)
        self.assertIn("System Status : READY", log)
        self.assertIn("Assigned GPIOs: 0 (UNASSIGNED)", log)
        self.assertIn("[NOT RUN] Physical GPIO checks", log)
        beats = [int(t) for t in re.findall(r"\[HEARTBEAT\] Uptime: (\d+) ms", log)]
        self.assertGreaterEqual(len(beats), 5, log)
        for a, b in zip(beats, beats[1:]):
            self.assertAlmostEqual(b - a, 3000, delta=50)


if __name__ == "__main__":
    unittest.main()
