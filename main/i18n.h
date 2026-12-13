#ifndef I18N_H_
#define I18N_H_

// Sabaidee Bitcoin - simple UI translation (English / Lao).
//
// Translation is by exact, case-sensitive match of the English UI string against the
// table generated from i18n/lao.tsv. Strings not in the table are shown unchanged, so
// recovery words, addresses and amounts are never altered.
//
// Lao text (UTF-8) is converted to the 8-bit encoding used by the Lao bitmap font:
//   ASCII unchanged, U+0E81..U+0EDF -> 0x81..0xDF, and tone marks U+0EC8..U+0ECB that
//   sit above an upper vowel (or before SARA AM) -> 0xE8..0xEB (raised variants).

#include <jlocale.h>
#include <stdbool.h>
#include <stddef.h>

#define LOCALE_LO 1

void i18n_set_locale(jlocale_t locale);
jlocale_t i18n_get_locale(void);
bool i18n_is_lao(void);

// Returns the translation for the current locale, or 'en' itself if none.
// Only the firmware's own text (string literals in flash) is translated; text from
// apps, addresses, passphrases and recovery words are always returned unchanged.
const char* i18n_translate(const char* en);

// True if the UTF-8 string contains Lao characters.
bool i18n_has_lao_utf8(const char* text);

// Convert UTF-8 (ASCII + Lao) to the Lao font encoding. Always NUL-terminates.
// Characters the font can't draw become '?'. Returns bytes written (excluding NUL).
size_t i18n_lao_utf8_to_font(const char* text, char* out, size_t out_len);

#endif // I18N_H_
