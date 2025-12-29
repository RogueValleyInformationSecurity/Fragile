#!/usr/bin/env python3
"""
FRAGILE Seed File Generator
Creates valid .frg files for use as fuzzer seeds.

File Format:
  [4 bytes] Magic: "FRAG"
  [2 bytes] Length: unsigned short (little-endian)
  [N bytes] Body: variable data
"""

import struct
import os

def create_seed(filename="valid.frg", body_size=10):
    """Create a valid FRAGILE file with the specified body size."""
    with open(filename, "wb") as f:
        f.write(b"FRAG")                        # Magic bytes
        f.write(struct.pack("<H", body_size))   # Length (unsigned short, little-endian)
        f.write(b"A" * body_size)               # Body data

    print(f"[+] Created {filename} ({4 + 2 + body_size} bytes total)")
    print(f"    Magic:  FRAG")
    print(f"    Length: {body_size}")
    print(f"    Body:   {'A' * min(body_size, 20)}{'...' if body_size > 20 else ''}")

def create_crash_file(filename="crash.frg"):
    """Create a file that will trigger the buffer overflow."""
    overflow_size = 256  # Much larger than the 128-byte buffer
    with open(filename, "wb") as f:
        f.write(b"FRAG")                            # Magic bytes
        f.write(struct.pack("<H", overflow_size))   # Length (will overflow!)
        f.write(b"A" * overflow_size)               # Overflow data

    print(f"[+] Created {filename} (WILL CRASH - {overflow_size} byte overflow)")
    print(f"    This file claims {overflow_size} bytes but buffer is only 128!")

if __name__ == "__main__":
    # Create seeds directory if it doesn't exist
    os.makedirs("seeds", exist_ok=True)

    print("\n  FRAGILE Seed Generator")
    print("  ======================\n")

    # Create a valid seed file for the fuzzer
    create_seed("seeds/valid.frg", body_size=10)
    print()

    # Create a few more valid variants
    create_seed("seeds/small.frg", body_size=1)
    print()
    create_seed("seeds/medium.frg", body_size=64)
    print()
    create_seed("seeds/max_safe.frg", body_size=128)
    print()

    # Create a crash test file (for manual testing)
    create_crash_file("crash_test.frg")

    print("\n[*] Seed files created in ./seeds/")
    print("[*] Use seeds/ directory with CERT BFF")
    print("[*] Run 'fragile.exe crash_test.frg' to verify crash behavior\n")
