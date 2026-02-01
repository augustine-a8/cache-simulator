#include "cache/cache.h"
#include "cache/ram.h"
#include <cache/memory_controller.h>

MemoryController::MemoryController() : ram(), cache(nullptr) {
  cache = Cache(&ram);
}

uint32_t MemoryController::read(uint32_t addr) { return cache.read(addr); }

void MemoryController::write(uint32_t addr, uint32_t data) {
  cache.write(addr, data);
}

void MemoryController::print_memory() { ram.print(); }