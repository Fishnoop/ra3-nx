// Optionsmenü und Bildratenanzeige. Das Menü öffnet sich mit Minus + Plus (Select + Start), auf dem PC mit F2.
#pragma once

#include <filesystem>
#include <memory>
#include <string>
#include <utility>

#include <imgui.h>

#include <rex/cvar.h>
#include <rex/ui/imgui_dialog.h>
#include <rex/ui/imgui_drawer.h>
#include <rex/ui/keybinds.h>
#include <rex/ui/overlay/debug_overlay.h>
#include <rex/ui/ui_event.h>
#include <rex/ui/windowed_app_context.h>

REXCVAR_DECLARE(int32_t, ra3_breite);
REXCVAR_DECLARE(int32_t, ra3_hoehe);
REXCVAR_DECLARE(bool, ra3_fps_anzeige);

#if REX_PLATFORM_SWITCH
extern "C" unsigned long long RexSwitchPerfGuestFrames(void);
extern "C" void RexSwitchPerfToggleAb(void);
#endif

// Solange irgendein Dialog angemeldet ist, zeichnet die Oberfläche jedes Bild mit. Deshalb gibt es die
// beiden Dialoge nur, solange sie etwas anzeigen.
class Ra3FpsAnzeige : public rex::ui::ImGuiDialog {
 public:
  explicit Ra3FpsAnzeige(rex::ui::ImGuiDrawer* drawer) : ImGuiDialog(drawer) {}

  bool NeedsContinuousRepaint() const override { return false; }

 protected:
  void OnDraw(ImGuiIO&) override {
#if REX_PLATFORM_SWITCH
    const auto werte = rex::ui::MuestrearFotogramas(RexSwitchPerfGuestFrames());
    ImGui::SetNextWindowPos(ImVec2(8, 8));
    ImGui::SetNextWindowBgAlpha(0.45f);
    if (ImGui::Begin("##ra3_fps", nullptr,
                     ImGuiWindowFlags_NoDecoration | ImGuiWindowFlags_NoInputs | ImGuiWindowFlags_NoNav |
                         ImGuiWindowFlags_NoSavedSettings | ImGuiWindowFlags_NoFocusOnAppearing |
                         ImGuiWindowFlags_AlwaysAutoResize)) {
      ImGui::SetWindowFontScale(1.6f);
      ImGui::Text("%.1f FPS", werte.fps);
    }
    ImGui::End();
#endif
  }
};

class Ra3Menue : public rex::ui::ImGuiDialog {
 public:
  Ra3Menue(rex::ui::ImGuiDrawer* drawer, rex::ui::WindowedAppContext& kontext,
           std::filesystem::path konfiguration)
      : ImGuiDialog(drawer), kontext_(kontext), konfiguration_(std::move(konfiguration)) {}

 protected:
  void OnDraw(ImGuiIO& io) override {
    ImGui::SetNextWindowPos(ImVec2(io.DisplaySize.x * 0.5f, io.DisplaySize.y * 0.5f), ImGuiCond_Always,
                            ImVec2(0.5f, 0.5f));
    ImGui::SetNextWindowBgAlpha(0.92f);
    if (std::exchange(neu_, false)) {
      ImGui::SetNextWindowFocus();
    }
    if (ImGui::Begin("Red Alert 3 - Optionen", nullptr,
                     ImGuiWindowFlags_NoCollapse | ImGuiWindowFlags_NoResize | ImGuiWindowFlags_NoMove |
                         ImGuiWindowFlags_NoSavedSettings | ImGuiWindowFlags_AlwaysAutoResize)) {
      ImGui::SetWindowFontScale(1.6f);
      // Das 16:9-Bild des Spiels, Breite und Höhe so, dass die Bildspeicher ohne Rest aufgehen.
      static constexpr struct {
        const char* name;
        int32_t breite, hoehe;
      } kStufen[] = {{"1280 x 720 (Original)", 1280, 720},
                     {"960 x 544", 960, 544},
                     {"800 x 448", 800, 448},
                     {"640 x 360 (am schnellsten)", 640, 360}};
      ImGui::TextUnformatted("Aufloesung (gilt nach dem Neustart des Spiels)");
      for (const auto& stufe : kStufen) {
        if (ImGui::RadioButton(stufe.name, REXCVAR_GET(ra3_breite) == stufe.breite)) {
          rex::cvar::SetFlagByName("ra3_breite", std::to_string(stufe.breite));
          rex::cvar::SetFlagByName("ra3_hoehe", std::to_string(stufe.hoehe));
        }
      }
      ImGui::Separator();
      ImGui::TextUnformatted("Grafiktreiber (gilt nach dem Neustart des Spiels)");
      const bool deko = rex::cvar::GetFlagByName("ra3_grafik") == "deko3d";
      if (ImGui::RadioButton("deko3D (schnell)", deko)) rex::cvar::SetFlagByName("ra3_grafik", "deko3d");
      if (ImGui::RadioButton("NVK (alt)", !deko)) rex::cvar::SetFlagByName("ra3_grafik", "any");
      ImGui::Separator();
      ImGui::TextUnformatted("NVK: Rechenaufgaben (gilt sofort)");
      static constexpr struct {
        const char* name;
        const char* wert;
      } kModi[] = {{"Automatisch (misst im Spiel, nimmt das Schnellere)", "-1"},
                   {"Wie deko3D", "7"},
                   {"NVK unveraendert", "0"}};
      const std::string modus = rex::cvar::GetFlagByName("gpu_rechenmodus");
      for (const auto& eintrag : kModi) {
        if (ImGui::RadioButton(eintrag.name, modus == eintrag.wert)) {
          rex::cvar::SetFlagByName("gpu_rechenmodus", eintrag.wert);
        }
      }
      ImGui::Separator();
      bool schatten = rex::cvar::GetFlagByName("gpu_shadow_maps") != "false";
      if (ImGui::Checkbox("Schatten", &schatten)) {
        rex::cvar::SetFlagByName("gpu_shadow_maps", schatten ? "true" : "false");
      }
      bool fps = REXCVAR_GET(ra3_fps_anzeige);
      if (ImGui::Checkbox("FPS anzeigen", &fps)) {
        rex::cvar::SetFlagByName("ra3_fps_anzeige", fps ? "true" : "false");
      }
      ImGui::Separator();
      if (ImGui::Button("Debug-Fenster ein/aus")) {
        Taste(rex::ui::VirtualKey::kF3);
      }
      if (ImGui::Button("Alle Einstellungen (Experten)")) {
        Taste(rex::ui::VirtualKey::kF4);
      }
#if REX_PLATFORM_SWITCH
      if (ImGui::Button("Grafik-Messung starten (90 s, Bild flackert)")) {
        RexSwitchPerfToggleAb();
        Taste(rex::ui::VirtualKey::kF2);
      }
#endif
      ImGui::Separator();
      if (ImGui::Button("Speichern und schliessen")) {
        rex::cvar::SaveConfig(konfiguration_);
        Taste(rex::ui::VirtualKey::kF2);
      }
      ImGui::SameLine();
      if (ImGui::Button("Schliessen")) {
        Taste(rex::ui::VirtualKey::kF2);
      }
    }
    ImGui::End();
  }

 private:
  // Erst nach dem Zeichnen, weil sich dabei Dialoge an- und abmelden.
  void Taste(rex::ui::VirtualKey taste) {
    kontext_.CallInUIThreadDeferred([taste] {
      rex::ui::KeyEvent ereignis(nullptr, taste, 1, false, false, false, false, false);
      rex::ui::ProcessKeyEvent(ereignis);
    });
  }

  rex::ui::WindowedAppContext& kontext_;
  std::filesystem::path konfiguration_;
  bool neu_ = true;
};

class Ra3Optionen {
 public:
  Ra3Optionen(rex::ui::ImGuiDrawer* drawer, rex::ui::WindowedAppContext& kontext,
              std::filesystem::path konfiguration)
      : drawer_(drawer), kontext_(kontext), konfiguration_(std::move(konfiguration)) {
    FpsAnpassen();
  }

  bool MenueOffen() const { return menue_ != nullptr; }

  void MenueUmschalten() {
    if (menue_) {
      menue_.reset();
    } else {
      menue_ = std::make_unique<Ra3Menue>(drawer_, kontext_, konfiguration_);
    }
    FpsAnpassen();
  }

 private:
  void FpsAnpassen() {
    if (!REXCVAR_GET(ra3_fps_anzeige)) {
      fps_.reset();
    } else if (!fps_) {
      fps_ = std::make_unique<Ra3FpsAnzeige>(drawer_);
    }
  }

  rex::ui::ImGuiDrawer* drawer_;
  rex::ui::WindowedAppContext& kontext_;
  std::filesystem::path konfiguration_;
  std::unique_ptr<Ra3Menue> menue_;
  std::unique_ptr<Ra3FpsAnzeige> fps_;
};
