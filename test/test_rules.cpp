// T1-T7 on the same rules the ESP32 runs, with a simulated clock.
//   g++ -std=c++17 -o test_rules test/test_rules.cpp && ./test_rules
#include <cstdio>
#include "../src/rules.h"
Classroom r; uint32_t now = 0; int fails = 0;
void run(float sec, bool motion, float lux, float t) { for (int i = 0; i < sec * 20; i++) { now += 50; r.update(now, motion, lux, t); } }
void check(const char* id, bool ok, const char* cond) { printf("%s\t%s\t%s\tlight %s, fan %s\n", id, ok ? "PASS" : "FAIL", cond, r.light ? "ON" : "OFF", r.fan ? "ON" : "OFF"); fails += !ok; }
int main() {
  run(1, true, 50, 25);    check("T1", r.light, "50 lux, motion");
  run(1, true, 800, 25);   check("T2", !r.light, "800 lux, motion");
  run(1, true, 800, 31);   check("T3", r.fan, "occupied, 31 C");
  run(1, true, 800, 26);   check("T4", !r.fan, "occupied, 26 C");
  run(1, true, 800, 28.5); bool stayedOff = !r.fan; check("T5a", stayedOff, "28.5 C reached from 26 C: stays OFF");
  run(1, true, 800, 31); run(1, true, 800, 28.5); check("T5b", r.fan, "28.5 C reached from 31 C: stays ON");
  run(1, true, 50, 31); run(29.5, false, 50, 31); check("T6a", r.light && r.fan, "29.5 s without motion: still ON");
  run(0.5, false, 50, 31); check("T6b", !r.light && !r.fan, "30 s without motion: both OFF");
  run(0.05, true, 50, 31); check("T7", r.light && r.fan, "motion again, 50 lux, 31 C");
  return fails;
}
