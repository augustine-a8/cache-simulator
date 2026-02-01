# Simple CPU Cache + RAM Simulator

A lightweight, educational simulator of a set-associative write-back cache with tree-based PLRU replacement policy, interfaced with a simple byte-addressable main memory (RAM) model.

Built in modern C++ to help understand cache behavior, address decoding, replacement policies, write-back vs write-allocate, and memory hierarchy basics.

## Features

- **Direct-mapped / Set-associative cache** (configurable associativity)
- **Write-back + write-allocate** policy
- **Tree-based Pseudo-LRU (PLRU)** replacement policy (very efficient approximation of LRU)
- 64-byte cache lines
- 512 KiB total cache size (1024 sets × 8 ways × 64 B)
- Byte-addressable RAM (4 MB simulated main memory)
- Address breakdown (tag / index / offset) using bit manipulation
- Basic read/write interface to the cache
- Dirty bit tracking + write-back on eviction
- Simple hex dump of RAM contents for debugging

## Project Structure

## Cache Parameters (as implemented)

| Parameter          | Value      | Description                     |
| ------------------ | ---------- | ------------------------------- |
| Cache size         | 512 KiB    | Total data capacity             |
| Line size          | 64 bytes   | Standard modern cache line size |
| Associativity      | 8 ways     | 8-way set associative           |
| Number of sets     | 1024       | 2¹⁰ sets                        |
| Address bits       | 32-bit     | Full 32-bit physical addresses  |
| Offset bits        | 6 bits     | log₂(64)                        |
| Index bits         | 10 bits    | log₂(1024)                      |
| Tag bits           | 16 bits    | 32 − 6 − 10                     |
| Replacement policy | Tree PLRU  | Uses N-1 = 7 bits per set       |
| Write policy       | Write-back | + write-allocate                |

## Building the Project

### Prerequisites

- C++17 or later
- CMake 3.15+

### Build with CMake

```bash
mkdir build && cd build
cmake ..
cmake --build . --config Release
./Cache
```
