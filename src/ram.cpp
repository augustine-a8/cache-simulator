#include <cache/ram.h>
#include <cstdint>
#include <cstring>
#include <format>
#include <iostream>
#include <string>

Ram::Ram() : memory(std::make_unique<std::array<uint8_t, MEMORY_CAPACITY>>()) {
  memory.get()->fill(0x00);
  seed();
}

void Ram::read(uint32_t start_addr, uint8_t size, uint8_t *destination) {
  std::string message =
      std::format("Reading from main memory (address: 0x{:x})", start_addr);
  std::cout << message << std::endl;

  std::memcpy(destination, &memory.get()->at(start_addr), size);
}

void Ram::write(uint32_t start_addr, uint8_t size, uint8_t *source) {
  std::string message =
      std::format("Writing to main memory (address: 0x{:x})", start_addr);
  std::cout << message << std::endl;
  std::memcpy(&memory.get()->at(start_addr), source, size);
}

void Ram::print() {
  const int ROW_COUNT = 24;
  const int COL_COUNT = 12;

  for (uint32_t row = 0; row < ROW_COUNT; ++row) {
    for (uint32_t col = 0; col < COL_COUNT; ++col) {
      std::string r =
          std::format("0x{:x}\t", memory.get()->at(row * COL_COUNT + col));

      std::cout << r;
    }
    std::cout << std::endl;
  }

  for (uint8_t i = 0; i < 80; ++i) {
    std::cout << "-";
  }
  std::cout << std::endl;
}

void Ram::seed() {
  std::cout << "Seeding main memory with random data...." << std::endl;

  for (uint32_t i = 0; i < 24 * 12; ++i) {
    uint32_t base_addr = 0x0 + i;
    uint8_t value = base_addr * std::rand();
    std::memcpy(&memory.get()->at(base_addr), &value, sizeof(uint8_t));
  }
}