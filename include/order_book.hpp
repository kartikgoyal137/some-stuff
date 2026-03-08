#include "memory_pool.hpp"
#include "types.hpp"
#include <cstdint>

#ifndef ORDER_BOOK
#define ORDER_BOOK

struct PriceLevel {
  Order* head;
  Order* tail;
  uint64_t volume;
};

class OrderBook {
  PriceLevel bids[10000];
  PriceLevel asks[10000];
  Order* order_map[1000000];

  Order add_order(uint64_t price, uint32_t quantity, Side side);
  void  cancel_order(uint64_t order_id);
};

#endif
