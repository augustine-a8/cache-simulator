#include "cache/plru.h"
#include <algorithm>
#include <array>
#include <cache/cache.h>
#include <cstdint>
#include <cstring>
#include <format>
#include <iostream>

CacheSet::CacheSet() : plru(CACHE_WAYS) {}

CacheLine *CacheSet::find(uint32_t tag) {
  for (uint8_t i = 0; i < CACHE_WAYS; ++i) {
    if (cache_lines[i].is_valid && cache_lines[i].tag == tag) {
      plru.update(i); // update replacement info for set
      return &cache_lines[i];
    }
  }

  return nullptr;
}

CacheLine *CacheSet::replace(uint32_t tag, uint8_t *source, Ram *r,
                             uint32_t set_index) {
  uint8_t victim = plru.get_victim();

  if (cache_lines[victim].is_valid && cache_lines[victim].is_dirty) {
    // writeback to main memory
    // get memory address for victim line
    uint32_t base_addr = (cache_lines[victim].tag
                          << (CACHE_INDEX_BITS + CACHE_BYTE_OFFSET_BITS)) |
                         (set_index << CACHE_BYTE_OFFSET_BITS);

    // load victim line into a buffer
    std::array<uint8_t, CACHE_LINE_SIZE> buf;
    buf.fill(0x00);
    std::copy(cache_lines[victim].data.begin(), cache_lines[victim].data.end(),
              buf.begin());

    // write line back to memory at appropriate address
    r->write(base_addr, CACHE_LINE_SIZE, buf.data());
  }

  cache_lines[victim].tag = tag;
  cache_lines[victim].is_valid = true;
  cache_lines[victim].is_dirty = false;

  std::memcpy(cache_lines[victim].data.data(), source, CACHE_LINE_SIZE);
  plru.update(victim);

  return &cache_lines[victim];
}

Cache::Cache(Ram *r) : ram(r) {}

uint32_t Cache::read(uint32_t addr) {
  Address translated_addr(addr);

  CacheLine *line = cache_sets[translated_addr.index].find(translated_addr.tag);
  if (line) { // cache read hit
    std::string message = std::format(
        "Cache read hit. Reading from (address: 0x{:x}, set: {}, tag: {})",
        addr, translated_addr.index, translated_addr.tag);
    std::cout << message << std::endl;

    return *reinterpret_cast<uint32_t *>(
        &line->data[translated_addr.byte_offset]);
  } else { // cache read miss
    // find beginning of cache line
    std::cout << "Cache read miss. Load line from memory" << std::endl;

    uint32_t start_addr = addr & ~(CACHE_LINE_SIZE - 1);

    // allocate buffer to read from memory into before writing to cache
    std::array<uint8_t, CACHE_LINE_SIZE> buf;
    buf.fill(0x00);

    // read bytes from memory into buffer
    ram->read(start_addr, CACHE_LINE_SIZE, buf.data());

    // write byte to cache
    CacheLine *updated_line = cache_sets[translated_addr.index].replace(
        translated_addr.tag, buf.data(), ram, translated_addr.index);
    std::cout << std::format(
                     "Cache line loaded from memory to (address: 0x{:x}, "
                     "set: {}, tag: {})",
                     addr, translated_addr.index, translated_addr.tag)
              << std::endl;

    return *reinterpret_cast<uint32_t *>(
        &updated_line->data[translated_addr.byte_offset]);
  }
}

void Cache::write(uint32_t addr, uint32_t data) {
  Address translated_addr(addr);

  CacheLine *line = cache_sets[translated_addr.index].find(translated_addr.tag);
  if (line) { // cache write hit
    std::string message = std::format(
        "Cache write hit. Writing to (address: 0x{:x}, set: {}, tag: {})", addr,
        translated_addr.index, translated_addr.tag);
    std::cout << message << std::endl;

    *reinterpret_cast<uint32_t *>(&line->data[translated_addr.byte_offset]) =
        data;
    line->is_dirty = true;
    line->is_valid = true;
  } else { // cache write miss
    // find beginning of cache line
    std::cout << "Cache write miss. Loading line from memory" << std::endl;

    uint32_t start_addr = addr & ~(CACHE_LINE_SIZE - 1);

    // allocate buffer to read cache line from memory into before writing to
    // cache
    std::array<uint8_t, CACHE_LINE_SIZE> buf;
    buf.fill(0x00);

    // read from memory into buffer
    ram->read(start_addr, CACHE_LINE_SIZE, buf.data());

    // write buffer to cache
    CacheLine *updated_line = cache_sets[translated_addr.index].replace(
        translated_addr.tag, buf.data(), ram, translated_addr.index);
    std::cout << std::format(
                     "Cache line loaded from memory to (address: 0x{:x}, "
                     "set: {}, tag: {})",
                     addr, translated_addr.index, translated_addr.tag)
              << std::endl;

    // do write update
    *reinterpret_cast<uint32_t *>(
        &updated_line->data[translated_addr.byte_offset]) = data;
    updated_line->is_dirty = true;
    updated_line->is_valid = true;
  }
}