// Über das Album gestartet (Applet-Modus) bekommt ein Homebrew nur rund 400 MB. Das Spiel braucht den
// ganzen Speicher und würde beim Start abstürzen; stattdessen sagt es, wie es gestartet werden muss.
#include <stdlib.h>
#include <switch.h>

void Ra3SpeicherPruefen(void) {
    const AppletType typ = appletGetAppletType();
    if (typ == AppletType_Application || typ == AppletType_SystemApplication) {
        return;
    }
    ErrorApplicationConfig meldung;
    if (R_SUCCEEDED(errorApplicationCreate(
            &meldung, "Zu wenig Speicher: Red Alert 3 lässt sich nicht über das Album starten.",
            "Starte ein installiertes Spiel und halte dabei R gedrückt, bis das Homebrew-Menü erscheint. "
            "Wähle dort Red Alert 3."))) {
        errorApplicationShow(&meldung);
    }
    exit(0);
}
