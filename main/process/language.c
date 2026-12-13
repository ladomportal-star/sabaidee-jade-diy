#ifndef AMALGAMATED_BUILD
// Sabaidee Bitcoin - choose the UI language (English / Lao)
#include "../button_events.h"
#include "../gui.h"
#include "../i18n.h"
#include "../jade_assert.h"
#include "../storage.h"
#include "../ui.h"

// main/ui/dashboard.c
gui_activity_t* make_language_activity(void);

bool ui_language_chosen(void) { return storage_get_gui_flags() & GUI_FLAGS_LANG_CHOSEN; }

// Show the language menu. Returns true if a language was chosen (and saved).
bool select_ui_language(void)
{
    gui_activity_t* const act = make_language_activity();
    gui_set_current_activity(act);

    const int32_t ev_id = gui_activity_wait_button(act, BTN_LANGUAGE_EXIT);
    if (ev_id != BTN_LANGUAGE_EN && ev_id != BTN_LANGUAGE_LO) {
        return false;
    }

    const bool lao = (ev_id == BTN_LANGUAGE_LO);
    uint8_t flags = storage_get_gui_flags() | GUI_FLAGS_LANG_CHOSEN;
    flags = lao ? (flags | GUI_FLAGS_LANG_LAO) : (flags & ~GUI_FLAGS_LANG_LAO);
    if (!storage_set_gui_flags(flags)) {
        JADE_LOGE("Failed to persist language choice");
    }
    i18n_set_locale(lao ? LOCALE_LO : LOCALE_EN);
    return true;
}
#endif // AMALGAMATED_BUILD
