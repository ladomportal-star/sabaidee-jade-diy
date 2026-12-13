#ifndef AMALGAMATED_BUILD
#include "i18n.h"

#include <stdint.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    const char* en;
    const char* lo;
} i18n_entry_t;

// Sorted by English text (strcmp order) for bsearch - generated, see tools/mk_lao_strings.py
static const i18n_entry_t LAO_TABLE[] = {
#include "i18n_lao_table.inc"
};

static jlocale_t current_locale = LOCALE_EN;

// SECURITY: only the firmware's own UI text is ever translated. String literals live in
// the flash .rodata section, bounded by these linker symbols (ESP-IDF sections.ld).
// Anything else - a message or transaction from an app, an address, the user's
// passphrase, recovery words - is in RAM and is shown exactly as it is.
// (esp_ptr_in_drom() is NOT used: on ESP32-S3 its range overlaps PSRAM heap.)
#ifdef ESP_PLATFORM
extern const char _rodata_start[];
extern const char _rodata_end[];
static inline bool is_builtin_text(const char* p) { return p >= _rodata_start && p < _rodata_end; }
#else
// Host unit tests: a test may install its own check
static bool (*host_builtin_check)(const char*) = NULL;
void i18n_test_set_builtin_check(bool (*check)(const char*)) { host_builtin_check = check; }
static inline bool is_builtin_text(const char* p) { return host_builtin_check ? host_builtin_check(p) : true; }
#endif

void i18n_set_locale(const jlocale_t locale) { current_locale = (locale == LOCALE_LO) ? LOCALE_LO : LOCALE_EN; }

jlocale_t i18n_get_locale(void) { return current_locale; }

bool i18n_is_lao(void) { return current_locale == LOCALE_LO; }

static int compare_entry(const void* key, const void* elem)
{
    return strcmp((const char*)key, ((const i18n_entry_t*)elem)->en);
}

const char* i18n_translate(const char* en)
{
    if (current_locale != LOCALE_LO || !en || !*en || !is_builtin_text(en)) {
        return en;
    }
    const i18n_entry_t* const entry
        = bsearch(en, LAO_TABLE, sizeof(LAO_TABLE) / sizeof(LAO_TABLE[0]), sizeof(LAO_TABLE[0]), compare_entry);
    return entry ? entry->lo : en;
}

bool i18n_has_lao_utf8(const char* text)
{
    if (!text) {
        return false;
    }
    for (const uint8_t* p = (const uint8_t*)text; p[0] && p[1]; ++p) {
        if (p[0] == 0xE0 && (p[1] == 0xBA || p[1] == 0xBB)) {
            return true;
        }
    }
    return false;
}

static bool is_upper_vowel(const uint32_t cp)
{
    return cp == 0x0EB1 || (cp >= 0x0EB4 && cp <= 0x0EB7) || cp == 0x0EBB || cp == 0x0ECD;
}

// Decode one UTF-8 code point; returns 0xFFFD for anything malformed. Advances *pp.
static uint32_t next_codepoint(const uint8_t** pp)
{
    const uint8_t* p = *pp;
    uint32_t cp = 0xFFFD;
    size_t len = 1;
    if (p[0] < 0x80) {
        cp = p[0];
    } else if ((p[0] & 0xE0) == 0xC0 && (p[1] & 0xC0) == 0x80) {
        cp = ((p[0] & 0x1F) << 6) | (p[1] & 0x3F);
        len = 2;
    } else if ((p[0] & 0xF0) == 0xE0 && (p[1] & 0xC0) == 0x80 && (p[2] & 0xC0) == 0x80) {
        cp = ((p[0] & 0x0F) << 12) | ((p[1] & 0x3F) << 6) | (p[2] & 0x3F);
        len = 3;
    } else if ((p[0] & 0xF8) == 0xF0 && (p[1] & 0xC0) == 0x80 && (p[2] & 0xC0) == 0x80 && (p[3] & 0xC0) == 0x80) {
        len = 4; // outside the font
    }
    *pp = p + len;
    return cp;
}

size_t i18n_lao_utf8_to_font(const char* text, char* out, const size_t out_len)
{
    if (!out || !out_len) {
        return 0;
    }
    size_t written = 0;
    uint32_t prev = 0;
    const uint8_t* p = (const uint8_t*)(text ? text : "");
    while (*p && written + 1 < out_len) {
        const uint32_t cp = next_codepoint(&p);

        // Peek at the following code point (for SARA AM after a tone mark)
        const uint8_t* q = p;
        const uint32_t next = *q ? next_codepoint(&q) : 0;

        uint8_t b;
        if (cp >= 0x20 && cp <= 0x7E) {
            b = (uint8_t)cp;
        } else if (cp == '\n') {
            b = '\n';
        } else if (cp >= 0x0E81 && cp <= 0x0EDF) {
            b = (uint8_t)(0x80 + (cp - 0x0E80));
            if (cp >= 0x0EC8 && cp <= 0x0ECB && (is_upper_vowel(prev) || next == 0x0EB3)) {
                b += 0x20; // raised tone mark
            }
        } else {
            b = '?';
        }
        out[written++] = (char)b;
        prev = cp;
    }
    out[written] = '\0';
    return written;
}
#endif // AMALGAMATED_BUILD
