#include "types.hpp"

#ifndef MEMPOOL
#define MEMPOOL
class Pool {
  alignas(64) Order orders[1000000];
  Order* free_head;

  Pool () {
    free_head = &orders[0];
  }

  void allocate();
  void deallocate();

};

#endif
