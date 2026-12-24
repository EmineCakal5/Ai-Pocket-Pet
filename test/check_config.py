"""Validate the build profile and partition boundaries without a device."""
import configparser
import csv
from pathlib import Path
import unittest

ROOT = Path(__file__).resolve().parents[1]
CONFIG = configparser.ConfigParser()
CONFIG.read(ROOT / "platformio.ini", encoding="utf-8")
TARGET = CONFIG["env:esp32s3"]
SECTOR = 4096
APP_ALIGNMENT = 65536
FLASH_BYTES = 16 * 1024 * 1024


class BuildConfigTest(unittest.TestCase):
    def test_usb_monitor(self):
        self.assertIn("-DARDUINO_USB_CDC_ON_BOOT=1", TARGET["build_flags"].split())
        self.assertEqual(TARGET.getint("monitor_speed"), 115200)
        self.assertFalse(TARGET.getboolean("monitor_dtr"))
        self.assertFalse(TARGET.getboolean("monitor_rts"))
        self.assertNotIn("upload_port", TARGET)
        self.assertNotIn("monitor_port", TARGET)

    def test_memory_profile(self):
        self.assertEqual(TARGET["board_upload.flash_size"], "16MB")
        self.assertEqual(TARGET["board_build.flash_mode"], "qio")
        self.assertEqual(TARGET["board_build.arduino.memory_type"], "qio_opi")
        self.assertIn("-DBOARD_HAS_PSRAM", TARGET["build_flags"].split())

    def test_flash_layout(self):
        end = 0x9000  # First sector after the default partition table.
        slots = {}
        with (ROOT / TARGET["board_build.partitions"]).open(encoding="utf-8") as file:
            for row in csv.reader(file, skipinitialspace=True):
                if not row or row[0].startswith("#"):
                    continue
                name, kind, subtype, offset, size, _ = row
                start, length = int(offset, 0), int(size, 0)
                self.assertEqual(start, end, name)
                self.assertGreater(length, 0, name)
                self.assertEqual(length % SECTOR, 0, name)
                if kind == "app":
                    self.assertEqual(start % APP_ALIGNMENT, 0, name)
                    slots[subtype] = length
                end = start + length
        self.assertEqual(end, FLASH_BYTES)
        self.assertEqual(slots["ota_0"], slots["ota_1"])


if __name__ == "__main__":
    unittest.main()
