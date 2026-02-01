#ifndef RAM_H
#define RAM_H

#include <array>
#include <cstdint>
#include <memory>

const uint32_t MEMORY_CAPACITY = 4 * 1024 * 1024;

class Ram {
public:
  Ram();
  ~Ram() = default;

  void read(uint32_t start_addr, uint8_t size, uint8_t *destination);
  void write(uint32_t start_addr, uint8_t size, uint8_t *source);
  void print();

private:
  std::unique_ptr<std::array<uint8_t, MEMORY_CAPACITY>> memory;
  void seed();
};

#endif