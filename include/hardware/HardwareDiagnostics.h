// Run boot checks once and publish results over USB CDC.
#pragma once

namespace HardwareDiagnostics {
void run();
void report();
void heartbeat();
}
