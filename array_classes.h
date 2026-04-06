#ifndef ARRAY_CLASSES_H
#define ARRAY_CLASSES_H

#include <algorithm>
#include <iostream>
#include <stdexcept>

class Array {
protected:
  static const int MAX_SIZE = 100;
  unsigned char data[MAX_SIZE];
  int size;

public:
  Array(int n = 0, unsigned char val = 0) {
    size = (n > MAX_SIZE) ? MAX_SIZE : n;
    for (int i = 0; i < size; ++i)
      data[i] = val;
    for (int i = size; i < MAX_SIZE; ++i)
      data[i] = 0;
  }

  void rangeCheck(int index) const {
    if (index < 0 || index >= size) {
      throw std::out_of_range("Index out of bounds");
    }
  }

  unsigned char &operator[](int index) {
    rangeCheck(index);
    return data[index];
  }

  const unsigned char &operator[](int index) const {
    rangeCheck(index);
    return data[index];
  }

  int getSize() const { return size; }

  virtual Array *add(const Array *other) const = 0;

  virtual void print() const = 0;

  virtual ~Array() {}
};

class Decimal : public Array {
  int sign;

public:
  Decimal(int n = 1, int s = 1, unsigned char val = 0)
      : Array(n, val), sign(s) {}

  Array *add(const Array *other) const override {
    const Decimal *d = dynamic_cast<const Decimal *>(other);
    if (!d)
      return nullptr;

    int resSize = std::max(this->size, d->size);
    Decimal *result = new Decimal(resSize, 1);

    int carry = 0;
    for (int i = 0; i < resSize; ++i) {
      int v1 = (i < this->size) ? this->data[i] : 0;
      int v2 = (i < d->size) ? d->data[i] : 0;
      int sum = v1 + v2 + carry;
      result->data[i] = sum % 10;
      carry = sum / 10;
    }
    return result;
  }

  void print() const override {
    std::cout << (sign == 1 ? "+" : "-");
    for (int i = size - 1; i >= 0; --i)
      std::cout << (int)data[i];
  }
};

class Octal : public Array {
public:
  Octal(int n = 1, unsigned char val = 0) : Array(n, val) {}

  Array *add(const Array *other) const override {
    const Octal *o = dynamic_cast<const Octal *>(other);
    if (!o)
      return nullptr;

    int resSize = std::max(this->size, o->size);
    Octal *result = new Octal(resSize);

    int carry = 0;
    for (int i = 0; i < resSize; ++i) {
      int v1 = (i < this->size) ? this->data[i] : 0;
      int v2 = (i < o->size) ? o->data[i] : 0;
      int sum = v1 + v2 + carry;
      result->data[i] = sum % 8;
      carry = sum / 8;
    }
    return result;
  }

  void print() const override {
    for (int i = size - 1; i >= 0; --i)
      std::cout << (int)data[i];
    std::cout << " (8)";
  }
};

#endif