#include <cache/plru.h>
#include <cstdint>

PLRU::PLRU(uint8_t n) : num_of_ways(8), nodes(n, 0), plru_tree_levels(0) {
  while (n > 1) { // calculate depth of plru tree based on num_of_ways
    n >>= 1;
    plru_tree_levels++;
  }
}

uint8_t PLRU::get_victim() const {
  uint8_t node_idx = 0;
  uint8_t way = 0;

  for (uint8_t level = 0; level < plru_tree_levels; ++level) {
    way = (way << 1) | nodes[node_idx];
    node_idx = (node_idx << 1) | 1 | nodes[node_idx];
  }

  return way;
}

void PLRU::update(uint8_t accessed_way) {
  uint8_t node_idx = 0;
  for (uint8_t level = 0; level < 3; ++level) {
    bool went_right =
        (accessed_way & (1u << (plru_tree_levels - 1 - level))) != 0;
    nodes[node_idx] = !went_right;

    node_idx = (node_idx << 1) | 1 | went_right;
  }
}