# Hamming (7,4) Error Detection and Correction using ARM Cortex-M4

## Overview

This project implements a **Hamming (7,4) error detection and correction system** using C programming and ARM Cortex-M4 Assembly.

The system takes 4-bit input data and encodes it into a 7-bit codeword by adding three parity bits. During decoding, syndrome calculation is used to identify and correct single-bit errors, allowing the original 4-bit data to be recovered.

The project demonstrates the integration of C and ARM Assembly for implementing a practical error-control coding technique.

## Features

- Hamming (7,4) encoding with even parity.
- Parity-bit generation using ARM Assembly.
- Syndrome calculation using ARM Assembly.
- Detection and correction of single-bit errors.
- Recovery of the original 4-bit data.
- Automated testing covering all possible 4-bit inputs and single-bit error positions.

## Hamming (7,4) Encoding

The 7-bit codeword follows this arrangement:

| Position | 1 | 2 | 3 | 4 | 5 | 6 | 7 |
|---|---|---|---|---|---|---|---|
| Bit | P1 | P2 | D1 | P4 | D2 | D3 | D4 |

Where:
- `D1–D4` are the four input data bits.
- `P1`, `P2` and `P4` are the parity bits.
- Even parity is used for parity generation and checking.

## Implementation

The project uses a combination of C and ARM Assembly.

**C Programming**
- Organizes the input data and codeword.
- Handles encoding and decoding.
- Places the generated parity bits into the codeword.
- Uses the calculated syndrome to identify and correct errors.
- Runs the automated test cases and verifies the results.

**ARM Cortex-M4 Assembly**
- Calculates the three parity bits during encoding.
- Calculates the three syndrome bits during decoding.
- Returns the packed parity and syndrome values to the C functions.

## Testing and Verification

The implementation was tested using the Keil µVision simulator.

All 16 possible 4-bit input combinations (`0000` to `1111`) were tested under the following conditions:

1. No error introduced.
2. Single-bit error introduced at each of the seven codeword positions.

This gives a total of:

**16 × (1 + 7) = 128 test cases**

Each test verifies that:
- The encoder generates the expected codeword.
- The syndrome correctly identifies the error position.
- The decoder corrects the corrupted bit.
- The original input data is successfully recovered.

### Test Results

| Parameter | Result |
|---|---:|
| Total test cases | 128 |
| Passed | 128 |
| Failed | 0 |

All 128 test cases passed successfully.

## Tools and Technologies

- **Processor Architecture:** ARM Cortex-M4
- **Programming Languages:** C, ARM Assembly
- **IDE:** Keil µVision
- **Compiler:** ARM Compiler 6 (ARMCLANG)
- **Testing Environment:** Keil Simulator

## Limitations

The implementation supports the detection and correction of **single-bit errors**. Multiple-bit error correction is not supported.

## Project Structure

The main implementation consists of:

- `main.c` – C implementation of Hamming encoding, decoding, and automated testing.
- `hamming_asm.s` – ARM Assembly implementation of parity and syndrome calculations.

## Conclusion

This project demonstrates the implementation of Hamming (7,4) error detection and correction on an ARM Cortex-M4 platform. By combining C with ARM Assembly, it provides an understanding of error-control coding, bitwise operations, processor registers, and interfacing between high-level and assembly-level programming.

The implementation was successfully verified through 128 automated test cases using the Keil simulator.
