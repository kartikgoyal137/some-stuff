#include <cstdint>

#ifndef TYPES
#define TYPES


enum class Side : uint8_t {
  BID;
  ASK;
};

struct Order { //40 bytes
  Order* next;
  Order* prev;
  uint64_t price;
  uint64_t id;
  uint32_t qty;
  Side side;
  uint8_t pad[3];
};



#endif
