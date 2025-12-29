# FRAGILE

*"Fra-GEE-lay... it must be Italian!"*

An intentionally vulnerable file parser for fuzzing practice with [CERT BFF](https://vuls.cert.org/confluence/display/tools/CERT+BFF+-+Basic+Fuzzing+Framework).

## Setup

### Prerequisites

Install Visual Studio 2022 with C++ build tools:

```powershell
winget install Microsoft.VisualStudio.2022.BuildTools --override "--add Microsoft.VisualStudio.Workload.VCTools --includeRecommended --quiet --wait"
```

Or if you prefer the full IDE:

```powershell
winget install Microsoft.VisualStudio.2022.Community --override "--add Microsoft.VisualStudio.Workload.NativeDesktop --includeRecommended --quiet --wait"
```

Install Python (for seed generation):

```powershell
winget install Python.Python.3.12
```

### Build

Open a **Developer Command Prompt for VS 2022** and run:

```cmd
build.bat
```

Or compile manually with security protections disabled:

```cmd
cl.exe /Od /Zi /GS- /sdl- /D_CRT_SECURE_NO_WARNINGS fragile.cpp /Fe:fragile.exe /link /DYNAMICBASE:NO /NXCOMPAT:NO /FIXED
```

### Generate Seed Files

```cmd
python seed.py
```

This creates:
- `seeds/valid.frg` - 10-byte body (safe)
- `seeds/small.frg` - 1-byte body (safe)
- `seeds/medium.frg` - 64-byte body (safe)
- `seeds/max_safe.frg` - 128-byte body (boundary)
- `crash_test.frg` - 256-byte body (CRASHES)

## File Format (.frg)

| Offset | Size | Description |
|--------|------|-------------|
| 0x00 | 4 | Magic bytes: `FRAG` |
| 0x04 | 2 | Length (little-endian unsigned short) |
| 0x06 | N | Body data |

## The Vulnerability

The parser reads a 2-byte length field, then blindly copies that many bytes into a **128-byte stack buffer** without bounds checking:

```c
char stack_buffer[128];
size_t bytes_read = fread(stack_buffer, 1, data_len, fp);  // OOPS!
```

When `data_len > 128`, the return address gets overwritten.

## Usage

```cmd
fragile.exe seeds\valid.frg    # Normal operation
fragile.exe crash_test.frg     # Triggers overflow -> crash
```

## Fuzzing with CERT BFF

1. Configure `bff.yaml`:
   - **Target:** `C:\path\to\fragile.exe`
   - **Command line template:** `fragile.exe @@`
   - **Seed directory:** `seeds\`

2. Run BFF and wait for crashes

3. The fuzzer will mutate the length field, eventually causing overflows

## Compiler Flags Explained

| Flag | Purpose |
|------|---------|
| `/Od` | Disable optimizations |
| `/Zi` | Generate PDB for crash analysis |
| `/GS-` | **Disable stack cookies** (critical!) |
| `/sdl-` | Disable additional security checks |
| `/DYNAMICBASE:NO` | Disable ASLR |
| `/NXCOMPAT:NO` | Disable DEP |
| `/FIXED` | Fixed base address |

## License

This is intentionally vulnerable software for educational purposes. Handle with care - it's FRAGILE!
