# Sabaidee Bitcoin – Secure Boot and Flash Encryption (LilyGO T-Display S3)

This locks the ESP32-S3 so that:

* it only runs firmware signed with **your** key (Secure Boot V2, RSA-3072), and
* the flash (firmware, encrypted wallet data) can't be read by plugging in a cable
  (Flash Encryption), and
* JTAG debugging is switched off.

> **WARNING – permanent.** These settings burn eFuses inside the chip. They can
> never be undone. A board locked to a key will only ever run firmware signed
> with that key. Lose the key = you can never update that board again.
> Leak the key = anyone can make firmware your boards will accept.

Two config profiles are provided:

| Profile | File | Use |
|---|---|---|
| Practice | `configs/sdkconfig_sabaidee_tdisplays3_practice.defaults` | Spare boards. Secure Boot on, flash encryption in *development* mode, USB download mode kept in *secure* mode so you can still re-flash. |
| Release | `configs/sdkconfig_sabaidee_tdisplays3_release.defaults` | Devices for real use / customers. Flash encryption in *release* mode, USB download mode **disabled** – updates only via OTA. |

Both remove `CONFIG_DEBUG_MODE` (no debug features in the firmware) and enable
**anti-rollback** (`CONFIG_BOOTLOADER_APP_SECURE_VERSION`, as retail Jade does), so a
locked device can't be downgraded to an older, vulnerable firmware you signed earlier.

Note: stock Jade firmware disables USB download mode from inside the app whenever
secure boot is on. The Sabaidee patch skips that **only** for the practice profile
(secure download mode), so practice boards stay re-flashable.

---

## 0. Before you start

* ESP-IDF v5.5.x set up and working (see main README).
* You have built and flashed the **normal** (non-secure) Sabaidee firmware and
  tested everything: setup, dice, restore, signing with Sparrow / Blockstream app.
* At least **2 spare boards** for practice.
* A USB-C **data** cable that doesn't disconnect easily. Don't unplug during the
  first boot after flashing (it is burning eFuses and encrypting flash).

## 1. Create your signing key (once, keep forever)

Do this on an offline computer if possible.

```bash
cd ~                      # the key lives OUTSIDE the repo, next to it
openssl genrsa -out sabaidee_signing_key.pem 3072
```

The configs expect it at `../sabaidee_signing_key.pem` relative to the repo,
so with the repo at `~/jade` the key must be `~/sabaidee_signing_key.pem`.

Back it up **at least twice, offline** (e.g. two encrypted USB sticks in
different places). Never commit it – `.gitignore` ignores `*signing_key*.pem`.

Record the key's public hash so you can recognise it later:

```bash
espsecure.py digest_sbv2_public_key --keyfile ~/sabaidee_signing_key.pem --output key_digest.bin
# (newer esptool v5: espsecure digest-sbv2-public-key ...)
sha256sum key_digest.bin
```

## 2. Check the board is still "fresh"

```bash
cd ~/jade
idf.py -p /dev/ttyACM0 efuse-summary | grep -i -E "SECURE_BOOT|SPI_BOOT_CRYPT|KEY_PURPOSE|DIS_DOWNLOAD"
```

Secure boot and flash encryption should show as **not** enabled.

## 3. Practice run (spare board only)

```bash
cd ~/jade
rm -rf build sdkconfig
cp configs/sdkconfig_sabaidee_tdisplays3_practice.defaults sdkconfig.defaults
idf.py set-target esp32s3
idf.py all
```

Flash the **bootloader** separately – with Secure Boot on, `idf.py flash`
does not flash it:

```bash
idf.py bootloader
# idf.py prints an "esptool ... write_flash ..." command – run exactly that, adding -p <port>
idf.py -p /dev/ttyACM0 flash          # partition table + signed app
```

If the board won't connect: hold **BOOT**, tap **RST**, release **BOOT**, retry.

Now press **RST** once and leave it alone for about a minute. On this first
boot the bootloader generates the flash-encryption key, encrypts the flash,
burns the Secure Boot eFuses and disables JTAG. If power is lost during this,
it restarts the process on the next boot.

Check the result:

```bash
idf.py -p /dev/ttyACM0 efuse-summary | grep -i -E "SECURE_BOOT_EN|SPI_BOOT_CRYPT_CNT|ENABLE_SECURITY_DOWNLOAD|DIS_.*JTAG"
```

Expect: `SECURE_BOOT_EN = True`, `SPI_BOOT_CRYPT_CNT` odd (enabled),
`ENABLE_SECURITY_DOWNLOAD = True`, JTAG disabled.

### Practice tests – all must pass

1. Device boots to the Sabaidee splash and works normally.
2. Create a wallet, set PIN, connect to the app, sign a test transaction.
3. **Unsigned firmware is refused:** build the normal (non-secure) config into a
   separate folder and try to install its `jade.bin` with `jade_ota.py` (section 5).
   The update must be rejected and the device must keep running the old version.
   Do NOT write an unsigned bootloader with esptool – that can leave the board unbootable.
4. **Flash can't be read:** `esptool.py --chip esp32s3 -p /dev/ttyACM0 read_flash 0 0x1000 dump.bin`
   must fail (secure download mode blocks reads).
5. **Updates still work:** build a new signed version and update with OTA
   (section 5).

Repeat the whole practice on a second board until it's routine.

## 4. Release build (real devices)

Same as section 3 but with the release profile:

```bash
rm -rf build sdkconfig
cp configs/sdkconfig_sabaidee_tdisplays3_release.defaults sdkconfig.defaults
idf.py set-target esp32s3
idf.py all
idf.py bootloader          # run the printed write_flash command with -p <port>
idf.py -p /dev/ttyACM0 flash
```

Press **RST**, wait for the first boot to finish. After this the USB
download mode is **permanently disabled**: esptool / browser flashers will
never work on this board again. All updates go through OTA.

## 5. Updating locked devices (OTA)

Build the new version with the same profile and key, then:

```bash
pip install -r jade-client-requirements.txt
python jade_ota.py --noagent --serialport /dev/ttyACM0 --fwfile build/jade.bin
```

Confirm the update on the device screen. The bootloader only accepts images
signed with your key, so a wrong or tampered file will not boot.

Note: the official Blockstream app's "update firmware" only offers Blockstream
firmware – your locked boards can't run it (wrong signature), which is what you
want. Use `jade_ota.py` (or your own update page) for Sabaidee releases.

## 6. Anti-rollback (secure version)

Every release has a *secure version* (starts at 1). The device refuses any
firmware with a lower number than the highest it has accepted.

* Normal releases: keep the same number.
* Release that fixes a **security bug**: increase `CONFIG_BOOTLOADER_APP_SECURE_VERSION`
  by 1 so the old, vulnerable version can never be installed again.
* Each increase burns an eFuse bit and the number of bits is limited – only
  increase it for real security fixes.

## 7. Release checklist

- [ ] Signing key generated offline, 2+ offline backups, never in git
- [ ] Key digest hash recorded in your release notes
- [ ] Secure version set correctly for this release
- [ ] Practice done on 2 boards, all 5 practice tests passed
- [ ] Release firmware built from a tagged commit (reproducible build)
- [ ] SHA256 of `build/jade.bin` published with each release
- [ ] Device fully tested after locking (setup, restore, sign, OTA)
- [ ] Customers told: no secure element; use a passphrase for larger amounts

## Limitations (be honest with users)

* ESP32 chips have no secure element. Lab fault-injection attacks against
  ESP32-family secure boot/flash encryption have been published. Secure boot +
  flash encryption + the blind PIN server raise the bar a lot, but a passphrase
  is still recommended for larger amounts.
* The PIN server protects the stored seed only if it stays honest and online –
  plan to run your own (see Jade's blind PIN server project).
