// ra3 - ReXGlue Recompiled Project

#include "generated/default/ra3_init.h"

#include "ra3_app.h"

REX_DEFINE_APP(ra3, Ra3App::Create)

// Prüft die Beweise aus flush_mode_flow.py: am PC läuft jede gestrichene Umschaltung noch als Vergleich mit.
#include <atomic>
#include <cstdio>
extern "C" volatile unsigned long long g_rex_flush_flow_checked = 0;
extern "C" void RexFlushFlowMismatch(int on) noexcept {
  static std::atomic<unsigned> n{0};
  if (const unsigned i = n++; i < 40 || i % 100000 == 0) {
    std::fprintf(stderr, "[flush] falscher Beweis (%d), Nr. %u, geprüft %llu, Aufrufer %p\n", on, i,
                 g_rex_flush_flow_checked, __builtin_return_address(0));
  }
}
