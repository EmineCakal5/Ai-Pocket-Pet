"""Exercise the compiled terminal simulator using scripted input and real output."""
from pathlib import Path
import subprocess
import unittest


ROOT = Path(__file__).resolve().parents[1]
PROGRAM = ROOT / ".pio/build/simulator/mimo"


def session(*commands):
    result = subprocess.run(
        [str(PROGRAM)], input="\n".join(commands) + "\n", encoding="utf-8",
        capture_output=True, check=True, timeout=5,
    )
    return result.stdout.split("\n> ")


class SimulatorTest(unittest.TestCase):
    def test_tap_and_long_shortcuts(self):
        initial, tap, hold, _ = session("touch", "long", "quit")
        self.assertIn("0 ms | Ruh hali IDLE", initial)
        self.assertIn("200 ms | Ruh hali HAPPY", tap)
        self.assertIn("Sevgi 35 | Etkileşim 1", tap)
        self.assertIn("1000 ms | Ruh hali HAPPY | İfade AFFECTION", hold)
        self.assertIn("Sevgi 50 | Etkileşim 2", hold)
        self.assertIn("Dokunma serbest", hold)

    def test_manual_release(self):
        frames = session("press", "wait 799ms", "wait 1ms", "release",
                         "wait 500ms", "wait 2500ms")
        self.assertIn("Göz açıklığı %75", frames[1])
        self.assertIn("Etkileşim 0", frames[2])
        self.assertIn("Kalpler %100", frames[3])
        self.assertIn("Dokunma serbest", frames[4])
        self.assertIn("Göz açıklığı %50", frames[5])
        self.assertIn("Gülümseme %0 | Kalpler %0", frames[6])
        self.assertIn("Etkileşim 1", frames[6])

    def test_presence_and_neglect(self):
        frames = session("face", "face", "wait 60", "lost", "wait 60")
        self.assertIn("Yüz var", frames[3])
        self.assertIn("Mutluluk 75", frames[3])
        self.assertIn("Etkileşim 1", frames[3])
        self.assertIn("Yüz yok", frames[4])
        self.assertIn("İlgisizlik 60000 ms", frames[5])
        self.assertIn("Mutluluk 70", frames[5])

    def test_battery_and_sound(self):
        frames = session("battery 0", "sound", "battery 20", "battery 21",
                         "wait 1500ms", "battery 100")
        self.assertIn("Pil %0", frames[1])
        self.assertIn("Ruh hali SLEEPY", frames[3])
        self.assertIn("Ruh hali SURPRISED", frames[4])
        self.assertIn("Ruh hali IDLE", frames[5])
        self.assertIn("Pil %100", frames[6])
        self.assertIn("Enerji 80", frames[6])

    def test_invalid_commands_do_not_change_state(self):
        invalid = ("wait", "wait -1", "wait 4294967296ms", "wait 4294968",
                   "release", "battery 101", "battery 2a", "touch now",
                   "wait 1 extra", "other", "battery", "battery -1", "battery 1.2",
                   "battery +21", "battery 20 0", "battery " + "9" * 1000,
                   "wait ms", "wait 0.5", "wait 1s", "wait 1 ms", "wait 5msms",
                   "quit now", "status 1", "face 1", "lost 1", "sound 1", "help x")
        frames = session(*invalid, "status", "quit", "sound")
        self.assertEqual(len(invalid) + 3, len(frames))
        for cmd, frame in zip(invalid, frames[1:-2]):
            with self.subTest(command=cmd):
                self.assertIn("Hata", frame)
        self.assertEqual(frames[0].split("Mimo | ")[-1], frames[-2].split("Mimo | ")[-1])
        self.assertEqual("", frames[-1])

    def test_rejected_commands_preserve_pending_touch(self):
        frames = session("press", "wait 799ms", "press", "touch", "long",
                         "release extra", "status", "wait 1ms", "release", "release")
        for frame in frames[3:7] + [frames[10]]:
            self.assertIn("Hata", frame)
        self.assertEqual(frames[2], frames[7])
        self.assertIn("800 ms | Ruh hali HAPPY | İfade AFFECTION", frames[8])
        self.assertIn("Sevgi 45 | Etkileşim 1", frames[9])

    def test_every_battery_percentage_in_both_directions(self):
        levels = list(range(101)) + list(range(100, -1, -1))
        frames = session(*(f"battery {level}" for level in levels))
        self.assertEqual(len(levels) + 2, len(frames))
        for level, frame in zip(levels, frames[1:]):
            with self.subTest(level=level):
                self.assertIn(f"Pil %{level} |", frame)
                expected = "SLEEPY" if level <= 20 else "IDLE"
                self.assertIn(f"Ruh hali {expected} | İfade {expected}", frame)
                self.assertIn("Mutluluk 60 | Enerji 80 | Sevgi 30 | Etkileşim 0", frame)

    def test_repeated_face_loss_and_redetection(self):
        frames = session("lost", "wait 59", "face", "face", "wait 600", "lost",
                         "wait 59", "lost", "wait 1", "face", "face")
        self.assertIn("Mutluluk 75", frames[5])
        self.assertIn("İlgisizlik 0 ms", frames[5])
        self.assertIn("Mutluluk 70", frames[9])
        self.assertIn("İlgisizlik 60000 ms", frames[9])
        self.assertIn("Mutluluk 85 | Enerji 80 | Sevgi 30 | Etkileşim 2", frames[11])
        self.assertEqual(frames[10], frames[11])

    def test_saturated_levels_and_sadness_priority(self):
        frames = session(*(["long"] * 10), "wait 3", "wait 840", "wait 600",
                         "touch", "touch", "touch", "wait 3")
        self.assertIn("Mutluluk 100 | Enerji 80 | Sevgi 100 | Etkileşim 10", frames[11])
        self.assertIn("Ruh hali AFFECTION", frames[11])
        self.assertIn("Mutluluk 30", frames[12])
        self.assertIn("Ruh hali SAD", frames[12])
        self.assertIn("Mutluluk 0 | Enerji 80 | Sevgi 100", frames[13])
        self.assertIn("Ruh hali SAD", frames[15])
        self.assertIn("Ruh hali AFFECTION", frames[17])
        self.assertIn("Mutluluk 45 | Enerji 80 | Sevgi 100 | Etkileşim 13", frames[17])

    def test_zero_time_and_maximum_whole_seconds(self):
        frames = session("  press  ", "wait 0", "wait 0ms", "release", "wait 4294967")
        self.assertEqual(frames[1], frames[2])
        self.assertEqual(frames[2], frames[3])
        self.assertIn("Sevgi 35 | Etkileşim 1", frames[4])
        self.assertIn("4294967000 ms | Ruh hali SAD", frames[5])

    def test_large_jump_and_clock_wrap(self):
        frames = session("sound", "wait 1ms", "wait 4294967295ms", "touch")
        self.assertIn("4294967296 ms | Ruh hali SAD", frames[3])
        self.assertIn("4294967496 ms", frames[4])
        self.assertIn("Etkileşim 1", frames[4])


if __name__ == "__main__":
    unittest.main()
