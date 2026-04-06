#include "array_classes.h"
#include <gtest/gtest.h>

TEST(ArrayTest, RangeCheckException) {
  Decimal d(5, 1, 0); // масив розміром 5
  EXPECT_NO_THROW(d[0]);
  EXPECT_NO_THROW(d[4]);
  EXPECT_THROW(d[5], std::out_of_range);
  EXPECT_THROW(d[-1], std::out_of_range);
}

TEST(ArrayTest, Initialization) {
  Decimal d(10, 1, 7);
  for (int i = 0; i < 10; ++i) {
    EXPECT_EQ(d[i], 7);
  }
}

TEST(DecimalTest, AdditionWithCarry) {
  Decimal d1(2, 1, 0);
  d1[0] = 9;
  d1[1] = 1;

  Decimal d2(2, 1, 0);
  d2[0] = 2;
  d2[1] = 0;

  Array *result = d1.add(&d2);

  ASSERT_NE(result, nullptr);
  EXPECT_EQ((*result)[0], 1); // Одиниці
  EXPECT_EQ((*result)[1], 2); // Десятки

  delete result;
}

TEST(OctalTest, OctalAddition) {
  Octal o1(1, 7);
  Octal o2(1, 1);

  Octal o1_big(2, 0);
  o1_big[0] = 7;
  Octal o2_big(2, 0);
  o2_big[0] = 1;

  Array *result = o1_big.add(&o2_big);

  ASSERT_NE(result, nullptr);
  EXPECT_EQ((*result)[0], 0); // 7+1 = 8 => 0 у вісімковій
  EXPECT_EQ((*result)[1], 1); // Перенос 1

  delete result;
}

TEST(PolymorphismTest, VirtualFunctionDispatch) {
  Array *ptr = new Decimal(2, 1, 5); // +55

  EXPECT_STREQ(typeid(*ptr).name(), typeid(Decimal).name());

  Decimal *dPtr = dynamic_cast<Decimal *>(ptr);
  EXPECT_NE(dPtr, nullptr);

  delete ptr;
}

int main(int argc, char **argv) {
  ::testing::InitGoogleTest(&argc, argv);
  return RUN_ALL_TESTS();
}