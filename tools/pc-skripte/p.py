p='/root/w/xbox360-nx/ra3_nvk/src/ra3_app.h'; s=open(p).read()
a='#include "ra3_optionen.h"\n'
s=s.replace(a,a+'''#include <rex/system/gpu_plugin.h>

REXCVAR_DEFINE_STRING(ra3_grafik, "any", "RA3", "Bildausgabe: any (Xbox-Nachbildung) oder deko3d")
    .lifecycle(rex::cvar::Lifecycle::kInitOnly);
''',1)
a='''  // The game's files, when --game_data_root'''
s=s.replace(a,'''  // Die Bildausgabe steckt im GPU-Plugin; hier geladen, damit ihr Name mitgegeben werden kann.
  void OnPreSetup(rex::RuntimeConfig& config) override {
    if (!config.graphics && !config.gpu_plugin.empty()) {
      const std::string grafik = REXCVAR_GET(ra3_grafik);
      config.graphics = rex::system::LoadGpuPlugin(config.gpu_plugin, grafik);
      REXLOG_INFO("Bildausgabe '{}': {}", grafik, config.graphics ? "geladen" : "FEHLER");
    }
  }

'''+a,1)
open(p,'w').write(s)
