#include <cstdint>

#ifndef TYPES_HPP
#define TYPES_HPP


enum class Side : uint8_t {
  BID;
  ASK;
};

class PriceLevel;

class Order {
  Order* next;
  Order* prev;
  PriceLevel* level;
  uint64_t price;
  uint64_t id;
  uint32_t qty;
  Side side;
  
  friend class PriceLevel;
public: 
  Order(uint64_t _id, Side side, uint32_t qty, uint64_t price);

  uint64_t getPrice() const;
  uint32_t getQuantity() const;
  uint64_t getOrderId() const;
  Side getSide() const;
  PriceLevel* getPriceLevel() const;

  void execute();
  void cancel();
  void modifyOrder(uint32_t new_qty, uint64_t new_price);
  void setQuantity(uint32_t new_qty);
  void partiallyFillOrder(uint32_t quantity);
  void print() const;
};

class PriceLevel {
  PriceLevel* left;
  PriceLevel* right;
  PriceLevel* parent;

  Order* head;
  Order* tail;
  uint64_t totalVolume;
  uint64_t price;
  uint32_t size;
  Side side;

  friend class Order;
public: 
  PriceLevel(uint64_t _price, Side _side, uint32_t size, uint64_t _totalVolume);
  ~PriceLevel();

  Order* getHeadOrder() const;
  uint64_t getPriceLevel() const;
  uint32_t getSize() const;
  uint64_t getTotalVolume() const;
  Side getSide() const;
  PriceLevel* getParent() const;
  PriceLevel* getLeft() const;
  PriceLevel* getRight() const;

  void setParent(PriceLevel* par);
  void setLeft(PriceLevel* _left);
  void setRight(PriceLevel* _right);
  void partiallyFillVolume(uint32_t quantity);

  void append(Order* _order);

  void printF() const;
  void printB() const;
  void print() const;
};

#endif
