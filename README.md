# C-Day-141-Huffman-Coding
# C Day 141 – Huffman Coding & Data Compression

## Description
A C program that implements Huffman Coding to generate variable-length binary codes based on character frequencies.

## File
- `huffman_coding.c`

## Concepts Used
- Huffman Coding
- Greedy Algorithm
- Binary Trees
- Recursion
- Character Frequency Analysis
- Data Compression

## Features
- Counts character frequencies.
- Builds a Huffman binary tree.
- Generates unique prefix codes.
- Encodes the input text.
- Supports spaces and standard byte characters.

## How to Compile
```bash
gcc huffman_coding.c -o huffman_coding
```

## How to Run
```bash
./huffman_coding
```

On Windows:
```bash
huffman_coding.exe
```

## Learning Outcome
Learned how Huffman Coding assigns shorter codes to frequently occurring characters to reduce encoded data length.

## Note
This is an educational encoder. It displays encoded bits but does not yet save a compressed file or implement decoding. The output codes are prefix codes, not a complete byte-packed compression format.
