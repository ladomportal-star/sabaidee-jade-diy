#ifndef KEYCHAIN_H_
#define KEYCHAIN_H_

#include "jade_assert.h"
#include "utils/network.h"

#include <stdbool.h>
#include <wally_bip32.h>
#include <wally_crypto.h>

#define PASSPHRASE_MAX_LEN 100
#define GASERVICE_PATH_LEN (HMAC_SHA512_LEN / 2)

typedef struct {
    uint32_t gaservice_path[GASERVICE_PATH_LEN];
    uint8_t master_unblinding_key[HMAC_SHA512_LEN];
    uint8_t seed[BIP32_ENTROPY_LEN_512];
    struct ext_key xpriv;
    struct ext_key cached_gaservice_main_root;
    struct ext_key cached_gaservice_subact_root;
    const struct ext_key* cached_service;
    size_t seed_len;
} keychain_t;

typedef enum { PASSPHRASE_NEVER, PASSPHRASE_ONCE, PASSPHRASE_ALWAYS } passphrase_freq_t;
typedef enum { PASSPHRASE_WORDLIST, PASSPHRASE_FREETEXT } passphrase_type_t;

void keychain_init_cache(void);
void keychain_set(const keychain_t* src, uint8_t userdata, bool temporary);
const struct ext_key* keychain_cached_service(const struct ext_key* service, bool subaccount_root);
void keychain_clear(void);

const keychain_t* keychain_get(void);
bool keychain_requires_passphrase(void);

// key flags
void keychain_set_passphrase_frequency(passphrase_freq_t freq);
passphrase_freq_t keychain_get_passphrase_freq();
void keychain_set_passphrase_type(passphrase_type_t type);
passphrase_type_t keychain_get_passphrase_type();
void keychain_set_confirm_export_blinding_key(const bool confirm_export);
bool keychain_get_confirm_export_blinding_key(void);
void keychain_persist_key_flags(void);

void keychain_set_temporary(void);
bool keychain_has_temporary(void);
uint8_t keychain_get_userdata(void);

// Temporarily cache mnemonic entropy (if using passphrase)
void keychain_cache_mnemonic_entropy(const char* mnemonic);

// Clear/set/get/compare the pinned/restricted network type
void keychain_clear_network_type_restriction(void);
void keychain_set_network_type_restriction(const network_type_t network_type);
network_type_t keychain_get_network_type_restriction(void);
bool keychain_is_network_id_consistent(const network_t network_id);
bool keychain_is_network_type_consistent(const network_type_t network_type);

// mnemonic returned should be freed by caller with wally_free_string
void keychain_get_new_mnemonic(char** mnemonic, size_t nwords);

// Dice-roll seed generation, mixed with device randomness.
// Uses the same construction as Coldcard's 'seed mixing' so it can be verified
// offline with Coldcard's public-domain verify_seed_mix.py (or tools/verify_dice_seed.py):
//   user    = SHA256("CC" 0x01 "D" || rolls_ascii)
//   mix     = "CC" 0x01 "S" "M" "D" || device_random(32) || user
//   entropy = SHA256(SHA256(mix))   - 12 words: first 16 bytes, 24 words: all 32
// The seed is unpredictable if EITHER the device RNG OR the dice are good.
// 'rolls' must contain only the characters '1'..'6'.
#define DICE_MIN_ROLLS_12_WORDS 50
#define DICE_MIN_ROLLS_24_WORDS 99
#define DICE_MAX_ROLLS 256
#define DICE_DEVICE_ENTROPY_LEN 32
size_t keychain_dice_min_rolls(size_t nwords);
bool keychain_get_new_mnemonic_from_dice(const uint8_t* device_entropy, size_t device_entropy_len, const char* rolls,
    size_t nrolls, size_t nwords, char** mnemonic);
WARN_UNUSED_RESULT bool keychain_get_new_privatekey(uint8_t* privatekey, size_t size);

bool keychain_has_pin(void);
uint8_t keychain_pin_attempts_remaining(void);
void keychain_erase_encrypted(void);

void keychain_derive_from_seed(const uint8_t* seed, size_t seed_len, keychain_t* keydata);
WARN_UNUSED_RESULT bool keychain_derive_from_mnemonic(
    const char* mnemonic, const char* passphrase, keychain_t* keydata);
WARN_UNUSED_RESULT bool keychain_complete_derivation_with_passphrase(const char* passphrase);

WARN_UNUSED_RESULT bool keychain_store(const uint8_t* aeskey, size_t aeslen);
WARN_UNUSED_RESULT bool keychain_load(const uint8_t* aeskey, size_t aeslen);
WARN_UNUSED_RESULT bool keychain_reencrypt(
    const uint8_t* curr_aeskey, size_t curr_aeslen, const uint8_t* new_aeskey, size_t new_aeslen);

#endif /* KEYCHAIN_H_ */
