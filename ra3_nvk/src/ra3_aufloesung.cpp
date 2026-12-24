// Interne Auflösung des Spiels: Es setzt sie beim Start mit festen Werten (1280 x 720). Alles Weitere
// (Bildspeicher, Viewports, Menüs) rechnet es daraus aus, deshalb genügt es, diese beiden Werte zu ersetzen.
#include "generated/default/ra3_init.h"

#include <chrono>
#include <cstdint>
#include <thread>

#include <rex/cvar.h>
#include <rex/hook.h>
#include <rex/logging.h>

REXCVAR_DEFINE_INT32(ra3_breite, 1280, "RA3", "Interne Breite des Spiels (Vielfaches von 16)")
    .range(640, 1280);
REXCVAR_DEFINE_INT32(ra3_hoehe, 720, "RA3", "Interne Hoehe des Spiels (Vielfaches von 16)")
    .range(360, 720);

REX_HOOK_RAW(sub_822937F8) {
  if (ctx.r4.u32 == 1280) {
    ctx.r4.u64 = uint32_t(REXCVAR_GET(ra3_breite)) & ~7u;
  }
  __imp__sub_822937F8(ctx, base);
}

REX_HOOK_RAW(sub_822938B0) {
  if (ctx.r4.u32 == 720) {
    ctx.r4.u64 = uint32_t(REXCVAR_GET(ra3_hoehe)) & ~7u;
  }
  __imp__sub_822938B0(ctx, base);
}

REX_HOOK_RAW(sub_827FB2A8) {
  REXLOG_INFO("[aufloesung] intern {} x {}", ctx.r3.u32, ctx.r4.u32);
  __imp__sub_827FB2A8(ctx, base);
}

REXCVAR_DEFINE_BOOL(ra3_fps_anzeige, true, "RA3", "Bildrate oben links anzeigen");

// Direct3D wartet hier in einer Schleife auf den Grafikteil und belegt dabei dauerhaft einen der drei
// Prozessorkerne. Mit einer kurzen Pause pro Durchlauf bleibt der Kern für die anderen Threads frei.
REX_HOOK_RAW(sub_829A9928) {
  std::this_thread::sleep_for(std::chrono::microseconds(50));
  __imp__sub_829A9928(ctx, base);
}
