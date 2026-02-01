#include <cache/memory_controller.h>
#include <format>
#include <iostream>

int main() {
  MemoryController mmu;

  mmu.print_memory();

  auto r1 = mmu.read(0x11b);
  std::cout << std::format("0x{:x}", r1) << std::endl;

  for (uint32_t k = 1; k < 2; ++k) {
    // uint32_t addr_base = k << 16;
    uint32_t addr_base = 0x11b;
    // std::cout << addr_base << std::endl;
    for (int o = 0; o < 64; ++o) {
      uint32_t value = 0x40 + k + o;
      mmu.write(addr_base + o, value); // 0x40, 0x41,... per line
    }
    ``
  }

  mmu.print_memory();

  // for (uint32_t k = 1; k < 2; ++k) {
  //   uint32_t addr_base = k << 16;
  //   // std::cout << addr_base << std::endl;
  //   for (int o = 0; o < 64; ++o) {
  //     uint32_t value = 0xAB + k + o;
  //     mmu.write(addr_base + o, value); // 0x40, 0x41,... per line
  //   }
  // }

  // mmu.print_memory();

  return 0;
}