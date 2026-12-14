# Cryptology Algorithms in C++

Implementations of classical and modern ciphers, plus attacks against some of them, written from scratch with only the C++ standard library. 

The goal is to show how each algorithm works, so the code favors readability over speed. **None of it is secure enough to protect real data.**

## Overview

| Program | Implements |
|---|---|
| [`affine_hill_vigenere_transposition_ciphers.cpp`](affine_hill_vigenere_transposition_ciphers.cpp) | Affine, Hill (2×2), shift and double columnar transposition ciphers, with attacks on several |
| [`simplified_des.cpp`](simplified_des.cpp) | One round of Simplified DES, printing each intermediate value |
| [`simplified-des-ecb-cbc-modes.cpp`](simplified-des-ecb-cbc-modes.cpp) | Two-round Simplified DES in ECB and CBC modes, plus an avalanche effect demo |
| [`simplified_des_brute_force_attack.cpp`](simplified_des_brute_force_attack.cpp) | Known-plaintext brute-force attack over all 512 keys |
| [`rsa.cpp`](rsa.cpp) | RSA key generation, encryption and decryption |

## Highlights

**Breaking ciphers**
- Recovers a Hill cipher key from a known plaintext/ciphertext pair by finding an invertible 2×2 matrix mod 26.
- Recovers an affine key from two known letters.
- Breaks a shift cipher (Vigenère with a one-letter key) with frequency analysis.
- Brute-forces Simplified DES, showing why a 9-bit key offers no real security.

**RSA without a big-number or crypto library**
- Sieve-based prime generation over a mod-30 candidate table.
- Euclidean and extended Euclidean algorithms to choose `e` and derive the private key `d`.
- Recursive square-and-multiply modular exponentiation, using `long long` intermediates to avoid overflow.

**Block cipher design**
- Feistel rounds with expansion, round keys and S-box substitution.
- ECB and CBC modes built on the same round function.
- Changing 1 plaintext bit changes 16 of 48 ciphertext bits in the CBC demo.

## Build and run

Each `.cpp` file is a standalone program. You need a C++17 compiler.

For ease of access, you can use an IDE:

- **VS Code:** With a C++ compiler and Microsoft's C/C++ extension installed, open a `.cpp` file and click **Run C/C++ File**.
- **Visual Studio:** Create an empty C++ project, drag one `.cpp` file onto **Source Files** in Solution Explorer, then press **Ctrl+F5**.

Or in terminal:

```sh
# GCC or Clang
g++ -std=c++17 rsa.cpp -o rsa
./rsa

# MSVC
cl /EHsc /std:c++17 rsa.cpp
rsa.exe
```

## Example: RSA

Primes and keys are chosen at random, so your values will differ.

```text
Please enter a positive integer value < 1000 to encrypt/decrypt using RSA: 42

p = 211
q = 277
n = 58447
phi = 57960
e = 57917
d = 43133
Encrypted = 54163
Decrypted = 42
```

## Limitations

- RSA uses primes under 450, no padding, and `std::mt19937`, which is not a cryptographically secure generator.
- Simplified DES is a teaching cipher and is trivially brute-forced.
- The classical ciphers expect letters and spaces only.
