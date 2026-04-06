#include "array_classes.h"
#include <iostream>
#include <typeinfo>

int main() {
  Array *d1 = new Decimal(3, 1, 5);
  Array *d2 = new Decimal(3, 1, 6);

  Array *o1 = new Octal(2, 7);
  Array *o2 = new Octal(2, 1);

  Array *objects[] = {d1, d2, o1, o2};

  std::cout << "--- Polymorphic objects info ---\n";
  for (auto obj : objects) {
    std::cout << "Type: " << typeid(*obj).name() << " | Value: ";
    obj->print();
    std::cout << std::endl;
  }

  std::cout << "\n--- Adding Decimals ---\n";
  Array *dSum = d1->add(d2);
  if (dSum) {
    d1->print();
    std::cout << " + ";
    d2->print();
    std::cout << " = ";
    dSum->print();
    std::cout << std::endl;
  }

  std::cout << "\n--- Adding Octals ---\n";
  Array *oSum = o1->add(o2);
  if (oSum) {
    o1->print();
    std::cout << " + ";
    o2->print();
    std::cout << " = ";
    oSum->print();
    std::cout << std::endl;
  }

  delete d1;
  delete d2;
  delete o1;
  delete o2;
  delete dSum;
  delete oSum;

  return 0;
}