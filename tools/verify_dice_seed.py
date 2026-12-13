#!/usr/bin/env python3
"""Verify a dice recovery phrase OFFLINE.

The wallet mixes 32 bytes of device randomness with your dice rolls, using the same
construction as Coldcard's seed mixing:

    user    = SHA256(b"CC\\x01D" + rolls)
    mix     = b"CC\\x01SMD" + device_random(32) + user
    entropy = SHA256(SHA256(mix))[:16 for 12 words, all 32 for 24 words]

To verify you need the 24 "device random" words you chose to record during setup,
plus every dice roll in order.

Usage (on an offline computer only):
    pip install mnemonic
    python3 verify_dice_seed.py
"""
from hashlib import sha256

from mnemonic import Mnemonic

M = Mnemonic("english")


def mix_seed(device_entropy: bytes, rolls: str, nwords: int) -> str:
    if len(device_entropy) != 32:
        raise ValueError("device random words must be 24 words (32 bytes)")
    if nwords not in (12, 24):
        raise ValueError("nwords must be 12 or 24")
    if not rolls or any(c not in "123456" for c in rolls):
        raise ValueError("rolls must contain only digits 1-6")
    if len(rolls) < (50 if nwords == 12 else 99):
        raise ValueError("not enough rolls")
    user = sha256(b"CC\x01D" + rolls.encode()).digest()
    seed = sha256(sha256(b"CC\x01SMD" + device_entropy + user).digest()).digest()
    return M.to_mnemonic(seed[:16] if nwords == 12 else seed)


if __name__ == "__main__":
    print("KEEP SECRET: run this offline only.\n")
    words = input("24 device random words: ").strip()
    if not M.check(words) or len(words.split()) != 24:
        raise SystemExit("invalid device random words")
    rolls = "".join(input("All dice rolls: ").split())
    nwords = int(input("Final length (12 or 24): "))
    print("\n" + mix_seed(bytes(M.to_entropy(words)), rolls, nwords))
