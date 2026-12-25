// Einstellungsmenü von Red Alert 3 (ra3_menue.cpp): das gemalte Menü und die Werte, die deko3d_backend.cpp braucht.
#pragma once

#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

int ra3_setting_1080p(void);          // am Fernseher 1920x1080
int ra3_setting_handheld_540p(void);  // im Handheld 960x540
int ra3_setting_fxaa(void);
int ra3_setting_short_shaders(void);
int ra3_setting_swap_resolves(void);  // nur beim Start gelesen

// Das offene Menü als w x h RGBA-Bild mit vormultipliziertem Alpha, nullptr wenn es zu ist. *changed = 1, wenn es neu
// gemalt wurde. Gültig bis zum nächsten Aufruf.
const uint32_t* ra3_menu_picture(int w, int h, int* changed);

#ifdef __cplusplus
}
#endif
