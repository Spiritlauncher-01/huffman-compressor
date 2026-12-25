# Huffman File Compressor

A binary file compressor and decompressor written from scratch in C using Huffman coding.

This project implements lossless compression by analyzing byte frequencies, constructing a Huffman tree, generating variable-length binary codes, and encoding files at the bit level.

## Features

- Lossless file compression and decompression.
- Huffman tree construction.
- Frequency analysis of all 256 possible byte values.
- Variable-length prefix code generation.
- Bit-level encoding and decoding.
- Custom binary file format.
- Frequency-table-based tree reconstruction.
- Dynamic memory allocation and cleanup.
- Handles empty files and single-symbol inputs.

## How It Works

The compressor uses **Huffman coding**, a lossless compression algorithm that assigns shorter binary codes to frequently occurring symbols and longer codes to less frequent symbols.

### Compression

1. Read the input file and calculate the frequency of each byte.
2. Construct a Huffman tree using the frequency table.
3. Generate binary codes by traversing the tree.
4. Encode the original file using those codes.
5. Pack encoded bits into bytes.
6. Write the header and compressed bitstream.

### Decompression

1. Read and validate the custom file header.
2. Recover the byte frequency table.
3. Reconstruct the Huffman tree.
4. Read the compressed bitstream.
5. Traverse the tree to decode the original bytes.
6. Stop after recovering the original file size.

## File Format

The compressed file uses a custom binary format.

| Component | Size |
|---|---:|
| Magic signature (`HUF1`) | 4 bytes |
| Byte frequency table | 1024 bytes |
| Compressed bitstream | Variable |

The frequency table contains 256 unsigned 32-bit frequency values, one for each possible byte value.

The original file size can be reconstructed by summing the frequencies.

The compressed bitstream stores Huffman codes packed into bytes.

The current implementation uses native-endian frequency values, so the format is not yet guaranteed to be portable across systems with different endianness.

## Usage

### Compile

```bash
gcc -Wall -Wextra -std=c11 compression.c -o compression
```

### Compress

```bash
./compression -c filename
```

### Decompress

```bash
./compression -d compress.bin
```

The compressor currently writes to `compress.bin`, and the decompressor writes the recovered file to `decompressed.bin`.

## Testing

Verify that decompression reproduces the original file byte-for-byte:

```bash
cmp original.bin decompressed.bin
```

No output from `cmp` means the files are identical.

## Technologies

- **Language:** C
- **Algorithm:** Huffman coding
- **Data structures:** Binary trees and arrays
- **File handling:** Binary file I/O
- **Memory management:** Dynamic allocation with `malloc()` and `free()`

## Learning Objectives

This project explores:

- Binary file formats.
- Huffman coding and prefix trees.
- Dynamic memory management.
- Recursion and tree traversal.
- Bitwise operations.
- Binary encoding and decoding.
- File I/O in C.
- Memory ownership and resource cleanup.

## Limitations

- The current format uses native-endian frequency values.
- The compressed output uses a fixed filename.
- Compression efficiency depends on the input data.
- Header validation and malformed-input handling can be extended further.

## Project Status

**Completed — core compression and decompression implemented.**

## License

MIT License
