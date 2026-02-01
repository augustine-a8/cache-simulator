#ifndef MEMORY_CONTROLLER_H
#define MEMORY_CONTROLLER_H

#include <cache/cache.h>
#include <cache/ram.h>

class MemoryController {
public:
  MemoryController();
  ~MemoryController() = default;

  uint32_t read(uint32_t addr);
  void write(uint32_t addr, uint32_t data);
  void print_memory();

private:
  Cache cache;
  Ram ram;
};

#endif