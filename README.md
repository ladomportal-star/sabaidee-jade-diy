<p align="center">
  <img src="docs/images/logo.png" alt="Sabaidee Bitcoin logo" width="420">
</p>

<h1 align="center">Sabaidee Bitcoin</h1>

<p align="center">
  A DIY Bitcoin hardware wallet for the <b>LilyGO T-Display S3</b>, built on the open-source
  <a href="https://github.com/Blockstream/Jade">Blockstream Jade</a> firmware.<br>
  Dice seed like Coldcard · English and Lao (ລາວ) · one-click install in your browser.
</p>

<p align="center">
  <a href="https://ladomportal-star.github.io/sabaidee-jade-diy/"><b>➜ Open the web installer</b></a> ·
  <a href="#how-to-flash">How to flash</a> ·
  <a href="#check-it-yourself">Check it yourself</a> ·
  <a href="https://github.com/ladomportal-star/sabaidee-jade-diy/actions/workflows/sabaidee-release.yml"><img src="https://github.com/ladomportal-star/sabaidee-jade-diy/actions/workflows/sabaidee-release.yml/badge.svg" alt="Build status"></a>
</p>

> [!WARNING]
> This is a **DIY, test-stage** wallet. It has not had an independent security audit, the board has no
> secure chip, and the browser build has secure boot **off**. Use it for learning and **small amounts**.
> For larger savings, use an official hardware wallet or follow the [secure boot guide](docs/SABAIDEE_SECURE_BOOT.md).

---

## What it looks like

![Sabaidee Bitcoin screens: boot splash, home, setup type, welcome, dice entry, sign transaction](docs/images/screens-en.png)

<details>
<summary><b>Lao language screens (ພາສາລາວ)</b>: creating a wallet and the keyboards</summary>

![Creating a wallet in Lao](docs/images/create-wallet-lao.png)

![Keyboards in Lao mode: recovery words stay A–Z](docs/images/keyboards-lao.png)

</details>

*Screens are simulations drawn with the device's own fonts; the real screen may differ slightly.*

## What is different from Jade

| | Jade original | Jade DIY | **Sabaidee Bitcoin** |
|---|---|---|---|
| Hardware | Blockstream device | Any supported ESP32 board | LilyGO T-Display S3 |
| Camera / QR air-gap | Yes | Camera boards only | No (no camera) |
| New wallet seed | Device randomness | Device randomness | Device, **or dice + device** (Coldcard method) |
| Language | English | English | **English + Lao** |
| Install | Signed updates in the app | Build and flash yourself | **One click in the browser** |
| Secure boot | On from the factory | Up to you | Off in browser build; profiles ready |

The code that signs transactions and messages, stores keys, talks to the PIN server, and handles USB/Bluetooth
is **Blockstream's code, unchanged** (0 lines changed). See every change yourself:
[compare with Jade f68906d](https://github.com/ladomportal-star/sabaidee-jade-diy/compare/f68906d...master).

## What you need

- **LilyGO T-Display S3** (ESP32-S3, 1.9" screen, 2 buttons).
- A **USB-C data cable**. Many cheap cables only charge; if no port appears, try another cable.
- A **computer** with **Chrome, Edge or Brave** (Windows, Mac, Linux or ChromeOS).
  Phones, Safari and Firefox can't flash: they don't support Web Serial.

## How to flash

### Option 1: in your browser (easiest)

![How to flash in 4 steps](docs/images/flash-steps.png)

1. Plug the T-Display S3 into your computer with the USB-C data cable.
2. Open **https://ladomportal-star.github.io/sabaidee-jade-diy/** and pick **English** or **ລາວ**.
3. Press **Install Sabaidee Bitcoin**, choose **USB JTAG/serial debug unit**, then **Connect**.
4. Tick **Erase device**, press **Install**, and wait until it says the installation is complete.
5. Press the **RST** button on the side of the board. The Sabaidee Bitcoin logo appears; follow the setup on screen.

> [!TIP]
> **No port in the list, or it won't connect?** Hold the **BOOT** button, tap **RST**, release **BOOT**,
> then press Install again. Still nothing: try another cable or USB port, and close any other app that
> uses the board (Arduino IDE, another browser tab, the Blockstream app).

> [!CAUTION]
> Installing **erases the board**, including any wallet on it. Have your recovery words written down first.
> Only install from this page, or from a file you built yourself. Fake firmware can steal your coins.

### Option 2: from the command line (esptool)

For people who prefer a terminal, or whose browser can't flash.

```bash
# 1. Download the firmware and its checksum
curl -LO https://ladomportal-star.github.io/sabaidee-jade-diy/sabaidee-tdisplays3.bin
curl -LO https://ladomportal-star.github.io/sabaidee-jade-diy/SHA256SUMS

# 2. Check the file (must print "OK")
sha256sum -c SHA256SUMS            # Mac: shasum -a 256 -c SHA256SUMS

# 3. Flash it (Python 3 needed)
pip install esptool
python -m esptool --chip esp32s3 erase_flash
python -m esptool --chip esp32s3 --baud 460800 write_flash 0x0 sabaidee-tdisplays3.bin
```

On Windows, check the file with `certutil -hashfile sabaidee-tdisplays3.bin SHA256` and compare it with `SHA256SUMS`
by eye. If esptool can't find the board, add `--port COM5` (Windows) or `--port /dev/ttyACM0` (Linux), and use the
BOOT/RST trick above. Press **RST** when it finishes.

### Option 3: build it yourself

Build the exact same file from source with Docker and compare the hash:
[docs/SABAIDEE_VERIFY_BUILD.md](docs/SABAIDEE_VERIFY_BUILD.md).
For a locked-down device with secure boot and flash encryption, see
[docs/SABAIDEE_SECURE_BOOT.md](docs/SABAIDEE_SECURE_BOOT.md).

## After flashing: first setup

1. Choose your language: **English** or **ລາວ** (change it later in Options → Settings → Language; once a wallet is unlocked: Options → Device → Settings → Language).
2. **Begin Setup** creates 12 or 24 words from the device's randomness, exactly like Jade.
   **Advanced Setup** lets you roll a real die (at least 50 rolls for 12 words, 99 for 24) mixed with the device's randomness.
3. Write the words on paper (never a photo), then confirm them on the device.
4. Connect a wallet app (below) and set your PIN.
5. **Test your backup before adding money:** unlock and note the wallet fingerprint shown on the home screen (8 letters/numbers), do a factory reset,
   restore from your words, and check the fingerprint is the same.

Recovery words are always shown in **English**, so they work in every other Bitcoin wallet.

## Wallet apps

Sabaidee still identifies itself as "Jade" over USB and Bluetooth, so Jade-compatible apps find it.
It has no camera, so QR modes can't be used.

| App | Desktop | Mobile | Connect Sabaidee by |
|---|---|---|---|
| Blockstream app | Yes | Yes | USB, Bluetooth |
| Sparrow | Yes | No | USB |
| Nunchuk | Yes | Yes | USB (desktop) |
| Specter | Yes | No | USB |
| Electrum | Yes | No | USB |
| BlueWallet | Yes | Yes | Not possible (QR only) |

App list from Blockstream's [compatible companion apps](https://help.blockstream.com/blockstream-jade/set-up-transact-recover-your-wallet/download-a-companion-app-for-jade).
Support for Sabaidee is expected, not yet tested app by app. Try each with a small amount first.

**Bluetooth** is off by default. To use it: unplug USB, then Options → (Device →) Settings → Bluetooth → enable,
and allow Bluetooth/Nearby devices permissions for the app on your phone.

## Check it yourself

You don't need to trust us. In order of effort:

1. **See every change**: [the compare page](https://github.com/ladomportal-star/sabaidee-jade-diy/compare/f68906d...master)
   lists every file changed from Blockstream Jade.
2. **Match the fingerprint**: the SHA-256 on the installer page must match `SHA256SUMS` from the
   [latest build](https://github.com/ladomportal-star/sabaidee-jade-diy/actions/workflows/sabaidee-release.yml).
3. **Test your backup** on the device (see first setup, step 5).
4. **Rebuild the firmware** and compare the hash: [docs/SABAIDEE_VERIFY_BUILD.md](docs/SABAIDEE_VERIFY_BUILD.md).
5. **Re-compute a dice seed offline** with [`tools/verify_dice_seed.py`](tools/verify_dice_seed.py)
   (only if you chose "Record device random words" when creating the wallet).

<details>
<summary><b>Security report</b>: what has been checked, and what is not proven yet</summary>

![Security report](docs/images/security-report.png)

</details>

## Troubleshooting

| Problem | Fix |
|---|---|
| No port appears | Use a data cable; hold BOOT, tap RST, release BOOT; try another USB port |
| "Failed to connect" | Close Arduino IDE, other tabs or apps using the board, then retry |
| Screen stays black after install | Press RST; if still black, flash again with **Erase device** ticked |
| The app doesn't find the device | Unplug and replug; close other wallet apps; for Bluetooth, enable it on the device first |
| Installer button doesn't work | Use Chrome, Edge or Brave on a computer (not a phone, Safari or Firefox) |

## Project files

| Path | What it is |
|---|---|
| `main/` | Firmware (Jade, plus the Sabaidee changes) |
| `i18n/lao.tsv` | Lao translations (English ⇥ Lao); edit here to improve wording |
| `installer/` | The web installer page |
| `tools/sabaidee_build.sh` | The build used by GitHub Actions |
| `tools/verify_dice_seed.py` | Offline dice-seed checker |
| `docs/SABAIDEE_*.md` | Rebuild and secure boot guides |
| [`README-jade.md`](README-jade.md) | Blockstream's original developer README |

## Licence and credits

Sabaidee Bitcoin is a fork of [Blockstream Jade](https://github.com/Blockstream/Jade), licensed under the
[GNU GPL v3](LICENSE). The dice seed mix follows Coldcard's published method. The Lao font is made from
Noto Sans Lao ([SIL Open Font License](i18n/NotoSansLao-OFL.txt)).
Sabaidee Bitcoin is not made or endorsed by Blockstream or Coinkite.

*It's been a while, sound money.*
