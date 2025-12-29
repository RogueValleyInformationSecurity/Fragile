/*
 * FRAGILE - "Fra-GEE-lay... it must be Italian!"
 *
 * An intentionally vulnerable file parser for fuzzing practice.
 * Parses .frg (Fragile) files with a classic stack buffer overflow.
 *
 * File Format:
 *   [4 bytes] Magic: "FRAG"
 *   [2 bytes] Length: unsigned short (little-endian)
 *   [N bytes] Body: variable data
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Fixed buffer size - small enough to easily overflow
#define BUFFER_SIZE 128

void parse_file(const char* filename) {
    FILE* fp = fopen(filename, "rb");
    if (!fp) {
        printf("[!] Error: Cannot open file %s\n", filename);
        return;
    }

    // 1. Check Magic Bytes (First 4 bytes must be "FRAG")
    char magic[5] = {0};
    if (fread(magic, 1, 4, fp) != 4) {
        printf("[!] Error: File too short for magic bytes.\n");
        fclose(fp);
        return;
    }

    if (memcmp(magic, "FRAG", 4) != 0) {
        printf("[!] Error: Invalid magic bytes. Not a FRAGILE file.\n");
        fclose(fp);
        return;
    }

    // 2. Read Data Length (Next 2 bytes)
    unsigned short data_len = 0;
    if (fread(&data_len, 1, 2, fp) != 2) {
        printf("[!] Error: Could not read length field.\n");
        fclose(fp);
        return;
    }

    printf("\n");
    printf("  FRAGILE - \"Fra-GEE-lay... it must be Italian!\"\n");
    printf("  =============================================\n\n");
    printf("[*] Parsing file: %s\n", filename);
    printf("[*] Header claims data size is: %d bytes\n", data_len);

    // VULNERABILITY:
    // We allocate 128 bytes on the stack, but we read 'data_len' bytes
    // into it. If 'data_len' > 128, we get a stack buffer overflow.
    char stack_buffer[BUFFER_SIZE];

    // Safety check? What safety check? :)
    size_t bytes_read = fread(stack_buffer, 1, data_len, fp);

    printf("[*] Successfully read %zu bytes into buffer.\n", bytes_read);

    // Simulate processing
    if (bytes_read > 0) {
        printf("[*] First byte of data: 0x%02X\n", (unsigned char)stack_buffer[0]);
    }

    fclose(fp);
}

int main(int argc, char* argv[]) {
    if (argc < 2) {
        printf("\n");
        printf("  FRAGILE - \"Fra-GEE-lay... it must be Italian!\"\n");
        printf("  =============================================\n\n");
        printf("  Usage: %s <input_file.frg>\n\n", argv[0]);
        printf("  A deliberately vulnerable file parser for fuzzing practice.\n");
        printf("  Handle with care - this package is FRAGILE!\n\n");
        return 1;
    }

    parse_file(argv[1]);

    printf("[*] Done.\n");
    return 0;
}
