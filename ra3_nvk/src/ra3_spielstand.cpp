// Eigene Namen für Spielstände. Das Spiel vergibt den Namen beim Speichern selbst ("Gefecht - Battlebase Beta 24.12.26
// 9:17:03am"), sub_822201E0 setzt ihn zusammen. Hier fragt danach die Bildschirmtastatur nach einem eigenen Namen, der
// wie der alte im Spielstand steht und in den Listen erscheint. Automatische Spielstände fragen nicht.
#include "generated/default/ra3_init.h"

#include <cstdint>
#include <map>
#include <string>

#include <rex/cvar.h>
#include <rex/hook.h>
#include <rex/kernel/xam/private.h>
#include <rex/logging.h>
#include <rex/string.h>

#include "../switch/host/include/rex/ra3_texte.h"

REXCVAR_DEFINE_BOOL(ra3_spielstandname, true, "RA3", "Beim Speichern von Hand nach dem Namen des Spielstands fragen");

namespace {

constexpr uint32_t kMaxZeichen = 32;

// Die Zeichenkette des Spiels: ein Zeiger auf UTF-16 (Big Endian), davor steht die Länge.
std::u16string Lesen(uint8_t* base, uint32_t zeichenkette) {
  const uint32_t text = REX_LOAD_U32(zeichenkette);
  std::u16string out;
  if (!text) return out;
  const uint32_t laenge = REX_LOAD_U16(text - 4);
  for (uint32_t i = 0; i < laenge; i++) out += char16_t(REX_LOAD_U16(text + i * 2));
  return out;
}

// Dateinamen hält das Spiel in einer Zeichenkette mit einem Byte je Zeichen.
std::string DateinameLesen(uint8_t* base, uint32_t zeichenkette) {
  const uint32_t text = REX_LOAD_U32(zeichenkette);
  std::string out;
  if (!text) return out;
  const uint32_t laenge = REX_LOAD_U16(text - 4);
  for (uint32_t i = 0; i < laenge; i++) out += char(REX_LOAD_U8(text + i));
  return out;
}

// Zuweisen mit den Funktionen des Spiels: aus dem Text auf dem Stapel wird eine Zeichenkette, die das Ziel übernimmt.
void Schreiben(PPCContext& ctx, uint8_t* base, uint32_t zeichenkette, const std::u16string& text) {
  constexpr uint32_t kRahmen = 256, kZeichenkette = 80, kText = 96;
  static_assert(kText + (kMaxZeichen + 1) * 2 <= kRahmen);
  const uint32_t r1 = ctx.r1.u32;
  REX_STORE_U32(r1 - kRahmen, r1);
  ctx.r1.u64 = r1 - kRahmen;
  uint32_t i = 0;
  for (; i < text.size() && i < kMaxZeichen; i++) REX_STORE_U16(ctx.r1.u32 + kText + i * 2, uint16_t(text[i]));
  REX_STORE_U16(ctx.r1.u32 + kText + i * 2, 0);
  ctx.r3.u64 = ctx.r1.u32 + kZeichenkette;
  ctx.r4.u64 = ctx.r1.u32 + kText;
  __imp__sub_827D0E58(ctx, base);  // Zeichenkette aus Text
  ctx.r3.u64 = zeichenkette;
  ctx.r4.u64 = ctx.r1.u32 + kZeichenkette;
  __imp__sub_827CFE98(ctx, base);  // Zuweisung
  ctx.r3.u64 = ctx.r1.u32 + kZeichenkette;
  __imp__sub_827CFB70(ctx, base);  // Freigabe
  ctx.r1.u64 = r1;
}

thread_local uint32_t t_auftrag = 0;  // der laufende Speicherauftrag: +8 der Dateiname

}  // namespace

// Speichert ein Spiel: r4 = der Auftrag. Ein leerer Dateiname darin ist ein neuer Spielstand, das Spiel trägt dann vor
// dem Zusammensetzen des Namens die nächste freie Datei ein (RA3_SAVE0.sav, ...).
REX_HOOK_RAW(sub_822221F8) {
  const uint32_t vorher = t_auftrag;
  t_auftrag = ctx.r4.u32;
  __imp__sub_822221F8(ctx, base);
  t_auftrag = vorher;
}

// r3 = die Zeichenkette für den Namen, auch der Rückgabewert.
REX_HOOK_RAW(sub_822201E0) {
  const uint32_t ziel = ctx.r3.u32;
  __imp__sub_822201E0(ctx, base);
  if (!t_auftrag || !REXCVAR_GET(ra3_spielstandname) || !rex::kernel::xam::xeXamHasKeyboard()) return;
  const std::string datei = DateinameLesen(base, t_auftrag + 8);
  if (!datei.starts_with("RA3_SAVE")) return;  // automatisch: RA3_CHECKPOINT_SAVE_...
  // Der zuletzt vergebene Name dieser Datei ist der Vorschlag, wenn sie überschrieben wird.
  static std::map<std::string, std::u16string> namen;
  const auto alt = namen.find(datei);
  const std::string vorschlag = rex::string::to_utf8(alt != namen.end() ? alt->second : Lesen(base, ziel));
  std::string text;
  if (rex::kernel::xam::xeXamShowKeyboard(ra3::Tr("Name des Spielstands"), "", vorschlag, kMaxZeichen, text) && !text.empty()) {
    const std::u16string name = rex::string::to_utf16(text);
    if (alt != namen.end() || text != vorschlag) namen[datei] = name;
    Schreiben(ctx, base, ziel, name);
    REXLOG_INFO("[spielstand] {} heisst '{}'", datei, text);
  }
  ctx.r3.u64 = ziel;
}
