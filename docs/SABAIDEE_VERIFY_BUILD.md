# Verify a Sabaidee Bitcoin firmware release yourself

Every release is built by GitHub Actions from the public source code, inside the
same pinned Docker image Blockstream uses for Jade. You can rebuild it yourself
and you must get **exactly the same SHA256 hash**. If you do, the firmware
contains nothing except the public code.

## What you need

* A computer with Docker (Linux, Windows with WSL2, or a recent Mac). About 10 GB free.
* git.

## 1. Get the exact source of the release

```bash
git clone --recursive https://github.com/ladomportal-star/sabaidee-jade-diy.git sabaidee
cd sabaidee
git checkout sabaidee-v1.0.0          # the release tag you want to check
git submodule update --init --recursive
```

## 2. Build it the same way the release was built

The folder must be mounted at `/builds/sabaidee/jade` – that path is part of the
firmware, so a different path gives a different hash.

```bash
docker run --rm -v "$PWD":/builds/sabaidee/jade \
  blockstream/jade_builder@sha256:cbf0aabee7513dc8cad8f1d69a5e00f5b73bcd0965a44254627c0de4bfc8c4f2 \
  bash /builds/sabaidee/jade/tools/sabaidee_build.sh
```

At the end it prints the hashes (also in `dist/SHA256SUMS`).

## 3. Compare

Compare with **all three** of these – they must be identical:

1. `SHA256SUMS` attached to the GitHub release,
2. the SHA256 shown on the web installer page,
3. the hash of the file you downloaded: `sha256sum sabaidee-tdisplays3.bin`.

If anything differs, do not install it, and please report it.

## 4. Install the file you verified (optional)

Install your own build instead of downloading:

```bash
esptool.py --chip esp32s3 -p /dev/ttyACM0 write_flash 0x0 dist/sabaidee-tdisplays3.bin
```

## Notes

* `sabaidee-tdisplays3.bin` is the full image (bootloader + partition table +
  app) for flashing at 0x0 – the web installer uses this one.
* `sabaidee-tdisplays3-app.bin` is the app only, used for OTA updates.
* This build is the **unlocked DIY** firmware (no secure boot). Locked devices
  run firmware signed with the Sabaidee signing key; that signature is added
  offline and is never stored on GitHub.
* If the hashes differ only for a dirty or untagged checkout, check that you
  checked out the exact tag and that `git status` is clean.
