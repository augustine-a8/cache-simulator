#ifndef PLRU_H
#define PLRU_H

#include <cstdint>
#include <vector>

class PLRU {
public:
  PLRU(uint8_t n);
  ~PLRU() = default;

  uint8_t get_victim() const;
  void update(uint8_t accessed_way);

private:
  uint8_t num_of_ways;
  uint8_t plru_tree_levels;
  std::vector<bool> nodes;
};

#endif