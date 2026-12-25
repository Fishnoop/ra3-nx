// ra3 - ReXGlue Recompiled Project
//
// Customize your app by overriding virtual hooks from rex::ReXApp.

#pragma once

#include <algorithm>
#include <cstdlib>
#include <filesystem>
#include <fstream>
#include <memory>
#include <optional>
#include <string>
#include <string_view>
#include <system_error>
#include <utility>
#include <vector>

#include <rex/filesystem.h>
#include <rex/rex_app.h>
#include <rex/ui/overlay/debug_overlay.h>


#include <rex/cvar.h>

#if RA3_DEKO3D
REXCVAR_DECLARE(bool, deko_compilar_solo_en_fondo);
#endif
#include <rex/filesystem/disc_image_extract.h>
#include <rex/filesystem/first_launch.h>
#include <rex/logging.h>

#if REX_PLATFORM_SWITCH
#include <rex/ui/switch_apm.h>
#include <rex/ui/switch_keyboard.h>
#include <switch.h>
extern "C" void Ra3SpeicherPruefen(void);
extern "C" void RexSwitchPerfReport(int on);
#endif

#include "ra3_optionen.h"
#include "../switch/host/include/rex/ra3_sprache.h"
#include <rex/system/gpu_plugin.h>

REXCVAR_DEFINE_STRING(ra3_grafik, "deko3d", "RA3", "Bildausgabe: deko3d oder any (Xbox-Nachbildung ueber NVK)")
    .lifecycle(rex::cvar::Lifecycle::kInitOnly);

class Ra3App : public rex::ReXApp {
 public:
  using rex::ReXApp::ReXApp;

  static std::unique_ptr<rex::ui::WindowedApp> Create(
      rex::ui::WindowedAppContext& ctx) {
#if REX_PLATFORM_SWITCH
    Ra3SpeicherPruefen();
#endif
    return std::unique_ptr<Ra3App>(new Ra3App(ctx, "ra3",
        PPCImageConfig));
  }

  // Optionsmenü des Spiels: Minus + Plus (Select + Start) halten, auf dem PC F2.
  // Die deko3D-Ausgabe zeichnet ihr eigenes Menü (switch/host/ra3_menue.cpp).
  void OnCreateDialogs(rex::ui::ImGuiDrawer* drawer) override {
    if (REXCVAR_GET(ra3_grafik) == "deko3d") return;
    optionen_ = std::make_unique<Ra3Optionen>(drawer, app_context(), config_path());
    rex::ui::RegisterBind("bind_ra3_optionen", "F2", "RA3-Optionen",
                          [this] { optionen_->MenueUmschalten(); });
  }
  bool IsAppMenuOpen() const override { return optionen_ && optionen_->MenueOffen(); }
  void OnShutdown() override {
    rex::ui::UnregisterBind("bind_ra3_optionen");
    optionen_.reset();
  }

  // Grafik: das Xenos-Plugin des SDK (Vulkan über NVK), derselbe Weg wie im Linux-Testbuild.
  void OnPostInitLogging() override {
    if (!rex::cvar::HasNonDefaultValue("gpu_plugin")) {
      rex::cvar::SetFlagByName("gpu_plugin", "xenos");
    }
    // Das Spiel und seine Erfolge richten sich nach der Sprache des Xbox-Profils. Ein früher gespeicherter Wert in
    // ra3.toml darf der gewählten Fassung nicht widersprechen.
    if (!daten_fehlen_.empty()) REXLOG_ERROR("{}", daten_fehlen_);
    if (sprache_) {
      rex::cvar::SetFlagByName("user_language", std::to_string(sprache_->xbox));
      setenv("RA3_SPRACHE_AKTIV", sprache_->id, 1);  // für das Menü (ra3_menue.cpp)
      REXLOG_INFO("Sprache: {}", sprache_->id);
    } else if (!rex::cvar::HasNonDefaultValue("user_language")) {
      rex::cvar::SetFlagByName("user_language", "3");
    }
#if REX_PLATFORM_SWITCH
    RexSwitchPerfReport(REXCVAR_GET(log_enabled));  // rex_perfil.log
    // Sparsame Vorgaben für die Switch; ra3.toml kann sie überschreiben.
    for (const auto& [name, wert] : {std::pair{"anisotropic_override", "0"},
                                     std::pair{"gamma_render_target_as_unorm16", "false"},
                                     std::pair{"debug_overlay_at_boot", "false"},
                                     // Zeichen- und Audio-Thread vor den übrigen Threads des Spiels: sonst warten sie
                                     // bis zu 10 ms hinter einem davon (Idee aus fh1-nx).
                                     std::pair{"switch_hilos_audio_juego", "RenderThread,RWAudioCore Dac"}}) {
      if (!rex::cvar::HasNonDefaultValue(name)) {
        rex::cvar::SetFlagByName(name, wert);
      }
    }
    // Das Switch-Profil gibt dem Xbox-Profil seinen Namen (Spielerliste, Spielstände). Die Spielstände selbst bleiben für
    // alle Profile dieselben.
    if (const std::string name = rex::ui::SelectSwitchProfile(); !name.empty()) {
      rex::cvar::SetFlagByName("user_name", name);
    }
    // Handheld: GPU 460,8 statt 307,2 MHz (ein Profil, das auch Verkaufsspiele nutzen). Am Dock ohne Wirkung.
    RexSwitchApmPedirGpuMhz(460);
    RexSwitchApmAplicar();
#endif
    if (!rex::filesystem::first_launch::Summary().empty()) {
      REXLOG_INFO("[first launch] {}", rex::filesystem::first_launch::Summary());
    }
  }

  // Die Bildausgabe steckt im GPU-Plugin; hier geladen, damit ihr Name mitgegeben werden kann.
  void OnPreSetup(rex::RuntimeConfig& config) override {
    // Eine früher gespeicherte kleinere Auflösung gilt nur für NVK: die deko3D-Ausgabe zeichnet immer 1280 x 720.
    if (REXCVAR_GET(ra3_grafik) == "deko3d") {
      rex::cvar::SetFlagByName("ra3_breite", "1280");
      rex::cvar::SetFlagByName("ra3_hoehe", "720");
    }
    if (!config.graphics && !config.gpu_plugin.empty()) {
      const std::string grafik = REXCVAR_GET(ra3_grafik);
      config.graphics = rex::system::LoadGpuPlugin(config.gpu_plugin, grafik);
      REXLOG_INFO("Bildausgabe '{}': {}", grafik, config.graphics ? "geladen" : "FEHLER");
    }
  }

  // The game's files, when --game_data_root is not given. Searched next to the
  // executable, in this order:
  //   1. on the Switch, an .iso there and no complete game/ folder: the disc is copied into game/ first
  //      (rex/filesystem/first_launch.h; the Switch cannot read a 7 GB image in place)
  //   2. a game_root/ or game/ folder with the extracted disc (sdmc:/ra3-nx/game/ on the Switch).
  //      Before the folder itself: the old port left a lone default.xex beside its NRO, without the maps.
  //      A game/ whose copy has not finished (game/.extracting) does not count.
  //      The language versions (ra3_sprache.h) also live in games/<name>/ here or one level up, on the Switch
  //      sdmc:/switch/games/<name>/; the menu's choice (ra3_sprache) decides, else English, else the first one found.
  //   3. the folder itself, if it holds default.xex
  //   4. elsewhere than the Switch, an .iso, the first in alphabetical order
  // Left empty if none is found: the SDK then says what is missing. Runs before
  // the config file is read, as in nfsmw (see nfsmw_pal/src/nfsmw_app.h).
  void OnConfigurePaths(rex::PathConfig& paths) override {
    // No shader compiled on the spot (it held the ring thread for seconds): before the config file is read, so
    // ra3.toml can still change it.
#if RA3_DEKO3D
    REXCVAR_SET(deko_compilar_solo_en_fondo, true);
#endif
    REXCVAR_SET(log_single_file, true);  // jeder Start überschreibt die Protokolle, der vorige bleibt als _vorher
    if (!paths.game_data_root.empty()) {
      return;
    }
    std::error_code ec;
    const auto folder = rex::filesystem::GetExecutableFolder();
    if (folder.empty() || !std::filesystem::is_directory(folder, ec)) {
      return;
    }
#if REX_PLATFORM_SWITCH
    static constexpr std::string_view kSkip[] = {"$SystemUpdate"};
    const rex::filesystem::first_launch::Options first_launch{"RED ALERT 3", "game", kSkip};
    if (auto extracted = rex::filesystem::first_launch::ExtractIfNeeded(folder, first_launch); !extracted.empty()) {
      paths.game_data_root = extracted;
      return;
    }
#endif
    ra3::SetMenuLanguage(EinstellungLesen(paths.config_path, "ra3_menuesprache"));  // für die Meldung unten
    const auto sprachen = ra3::FindLanguages(folder);
    if (const auto data = SpracheWaehlen(sprachen, EinstellungLesen(paths.config_path, "ra3_sprache"))) {
      sprache_ = data->language;
      paths.game_data_root = data->folder;
      return;
    }
    for (const auto& candidate : {folder / "game_root", folder / "game", folder}) {
      if (std::filesystem::is_regular_file(candidate / "default.xex", ec) &&
          !rex::filesystem::DiscExtractionUnfinished(candidate)) {
        paths.game_data_root = candidate;
        return;
      }
    }
    std::vector<std::filesystem::path> isos;
    for (const auto& e : std::filesystem::directory_iterator(folder, ec)) {
      std::string ext = e.path().extension().string();
      std::transform(ext.begin(), ext.end(), ext.begin(),
                     [](unsigned char c) { return char(std::tolower(c)); });
      if (ext == ".iso" && e.is_regular_file(ec)) {
        isos.push_back(e.path());
      }
    }
#if !REX_PLATFORM_SWITCH
    if (!isos.empty()) {
      paths.game_data_root = *std::min_element(isos.begin(), isos.end());
      return;
    }
#endif
    // Ohne Daten endet das Programm gleich. Der Grund kommt auf den Bildschirm und ins Protokoll.
    daten_fehlen_ = ra3::MissingDataMessage(sprachen, folder);
#if REX_PLATFORM_SWITCH
    ErrorApplicationConfig meldung;
    if (R_SUCCEEDED(errorApplicationCreate(&meldung, daten_fehlen_.c_str(), nullptr))) errorApplicationShow(&meldung);
#endif
  }

 private:
  // Die Einstellungen liest das SDK erst nach OnConfigurePaths; was vorher nötig ist, kommt von hier.
  static std::string EinstellungLesen(const std::filesystem::path& config, const std::string& name) {
    std::string wert;
    std::ifstream datei(config);
    for (std::string zeile; std::getline(datei, zeile);) {
      if (!zeile.starts_with(name + " ")) continue;
      const size_t a = zeile.find('"'), b = zeile.rfind('"');
      if (a != std::string::npos && b > a) wert = zeile.substr(a + 1, b - a - 1);
    }
    return wert;
  }

  // Die gewünschte Sprachfassung, wenn ihre Daten vollständig sind, sonst die erste vollständige (Englisch zuerst).
  static std::optional<ra3::LanguageData> SpracheWaehlen(const std::vector<ra3::LanguageData>& sprachen,
                                                         const std::string& wunsch) {
    std::optional<ra3::LanguageData> wahl;
    for (const auto& data : sprachen) {
      if (data.state != ra3::DataState::kReady) continue;
      if (!wahl || wunsch == data.language->id) wahl = data;
    }
    return wahl;
  }

  const ra3::Language* sprache_ = nullptr;
  std::string daten_fehlen_;
  std::unique_ptr<Ra3Optionen> optionen_;
};
