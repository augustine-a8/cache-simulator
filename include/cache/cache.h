#ifndef CACHE_H
#define CACHE_H

#include <array>
#include <cache/plru.h>
#include <cache/ram.h>
#include <cstdint>

const uint32_t CACHE_SIZE = 512 * 1024; // size of cache
const uint8_t CACHE_LINE_SIZE = 64;     // block size of cache
const uint8_t CACHE_WAYS = 8;           // number of ways per set
const uint32_t CACHE_SETS =
    CACHE_SIZE / (CACHE_LINE_SIZE * CACHE_WAYS); // number of sets in cache

const uint8_t CACHE_BYTE_OFFSET_BITS = 6;
const uint8_t CACHE_INDEX_BITS = 10;
const uint8_t CACHE_TAG_BITS = 16;

const uint8_t BYTE_OFFSET_MASK = 0x3F;
const uint16_t INDEX_MASK = 0x3FF;

struct Address {
  uint8_t byte_offset;
  uint32_t index;
  uint32_t tag;

  Address(uint32_t addr) {
    byte_offset = addr & BYTE_OFFSET_MASK;
    index = (addr >> CACHE_BYTE_OFFSET_BITS) & INDEX_MASK;
    tag = addr >> (CACHE_BYTE_OFFSET_BITS + CACHE_INDEX_BITS);
  }
};

struct CacheLine {
  bool is_valid;
  bool is_dirty;

  uint32_t tag;
  std::array<uint8_t, CACHE_LINE_SIZE> data;
};

class CacheSet {
public:
  CacheSet();
  ~CacheSet() = default;

  CacheLine *find(uint32_t tag);
  CacheLine *replace(uint32_t tag, uint8_t *source, Ram *r, uint32_t set_index);

private:
  std::array<CacheLine, CACHE_WAYS> cache_lines;
  PLRU plru;
};

class Cache {
public:
  Cache(Ram *r);
  ~Cache() = default;

  void initialize(Ram *r);
  uint32_t read(uint32_t addr);
  void write(uint32_t addr, uint32_t data);

private:
  std::array<CacheSet, CACHE_SETS> cache_sets;
  Ram *ram;
};

#endif