# Assignment: 02
# Operation: Grayscale
# Input: pikachu.ppm
# Output: pikachu-grayscale.ppm

# Checks performed:
// Tiny P3 inversion: (100, 150, 200) became (155, 105, 55).
// P1 conversion and inversion: 0, 1 became black, white in RGB
// Inverting twice restored the original pixel values.
// Grayscale on a 2x1 image produced (150, 150, 150, 85, 85, 85)
// One-pixel grayscale (30, 60, 90) became (60, 60, 60)
// Missing input and unsupported P6 format closed program
// Data leak check showed no diagnostics
// Pikachu image processed successfully
// Output to a nonexistent directory repored an error and
closed program

**FINAL SUBMISSION IS LABELLED a02**

## Compilation
This program was written and tested using g++ in Ubuntu/WSL.

to compile:

```bash

g++ -Wall -Wextra -g main.cpp Image.cpp -o main

