#include <gtest/gtest.h>

#include "s21_matrix_oop.h"

class S21MatrixTest : public ::testing::Test {
 protected:
  void SetUp() override {}

  void TearDown() override {}
};

// Тесты конструкторов
TEST_F(S21MatrixTest, DefaultConstructor) {
  s21::Matrix matrix;
  EXPECT_EQ(matrix.GetRows(), 3);
  EXPECT_EQ(matrix.GetCols(), 3);

  for (int i = 0; i < matrix.GetRows(); i++) {
    for (int j = 0; j < matrix.GetCols(); j++) {
      EXPECT_DOUBLE_EQ(matrix(i, j), 0.0);
    }
  }
}

TEST_F(S21MatrixTest, ParameterizedConstructor) {
  s21::Matrix matrix(2, 3);
  EXPECT_EQ(matrix.GetRows(), 2);
  EXPECT_EQ(matrix.GetCols(), 3);

  for (int i = 0; i < matrix.GetRows(); i++) {
    for (int j = 0; j < matrix.GetCols(); j++) {
      EXPECT_DOUBLE_EQ(matrix(i, j), 0.0);
    }
  }
}

TEST_F(S21MatrixTest, SquareConstructor) {
  s21::Matrix matrix(4);
  EXPECT_EQ(matrix.GetRows(), 4);
  EXPECT_EQ(matrix.GetCols(), 4);
}

TEST_F(S21MatrixTest, CopyConstructor) {
  s21::Matrix original(2, 2);
  original(0, 0) = 1.0;
  original(0, 1) = 2.0;
  original(1, 0) = 3.0;
  original(1, 1) = 4.0;

  s21::Matrix copy(original);
  EXPECT_EQ(copy.GetRows(), 2);
  EXPECT_EQ(copy.GetCols(), 2);
  EXPECT_DOUBLE_EQ(copy(0, 0), 1.0);
  EXPECT_DOUBLE_EQ(copy(0, 1), 2.0);
  EXPECT_DOUBLE_EQ(copy(1, 0), 3.0);
  EXPECT_DOUBLE_EQ(copy(1, 1), 4.0);
}

TEST_F(S21MatrixTest, MoveConstructor) {
  s21::Matrix original(2, 2);
  original(0, 0) = 1.0;
  original(0, 1) = 2.0;

  s21::Matrix moved(std::move(original));
  EXPECT_EQ(moved.GetRows(), 2);
  EXPECT_EQ(moved.GetCols(), 2);
  EXPECT_DOUBLE_EQ(moved(0, 0), 1.0);
  EXPECT_DOUBLE_EQ(moved(0, 1), 2.0);
  EXPECT_EQ(original.GetRows(), 0);
  EXPECT_EQ(original.GetCols(), 0);
}

// Тесты операторов присваивания
TEST_F(S21MatrixTest, CopyAssignment) {
  s21::Matrix original(2, 2);
  original(0, 0) = 5.0;
  original(1, 1) = 5.0;

  s21::Matrix copy;
  copy = original;

  EXPECT_EQ(copy.GetRows(), 2);
  EXPECT_EQ(copy.GetCols(), 2);
  EXPECT_DOUBLE_EQ(copy(0, 0), 5.0);
  EXPECT_DOUBLE_EQ(copy(1, 1), 5.0);
}

TEST_F(S21MatrixTest, SelfAssignment) {
  s21::Matrix matrix(2, 2);
  matrix(0, 0) = 1.0;
  matrix = matrix;

  EXPECT_EQ(matrix.GetRows(), 2);
  EXPECT_EQ(matrix.GetCols(), 2);
  EXPECT_DOUBLE_EQ(matrix(0, 0), 1.0);
}

// Тесты операторов доступа
TEST_F(S21MatrixTest, AccessOperator) {
  s21::Matrix matrix(2, 2);
  matrix(0, 0) = 1.5;
  matrix(1, 1) = 2.5;

  EXPECT_DOUBLE_EQ(matrix(0, 0), 1.5);
  EXPECT_DOUBLE_EQ(matrix(1, 1), 2.5);
}

TEST_F(S21MatrixTest, ConstAccessOperator) {
  const s21::Matrix matrix(2, 2);
  EXPECT_DOUBLE_EQ(matrix(0, 0), 0.0);
}

TEST_F(S21MatrixTest, AccessOperatorOutOfRange) {
  s21::Matrix matrix(2, 2);
  EXPECT_THROW(matrix(5, 5), std::out_of_range);
  EXPECT_THROW(matrix(-1, 0), std::out_of_range);
}

// Тесты сравнения
TEST_F(S21MatrixTest, EqMatrix) {
  s21::Matrix m1(2, 2);
  s21::Matrix m2(2, 2);
  s21::Matrix m3(2, 3);

  m1(0, 0) = 1.0;
  m1(0, 1) = 2.0;
  m1(1, 0) = 3.0;
  m1(1, 1) = 4.0;

  m2(0, 0) = 1.0;
  m2(0, 1) = 2.0;
  m2(1, 0) = 3.0;
  m2(1, 1) = 4.0;

  EXPECT_TRUE(m1.EqMatrix(m2));
  EXPECT_FALSE(m1.EqMatrix(m3));

  m2(1, 1) = 4.1;
  EXPECT_FALSE(m1.EqMatrix(m2));
}

TEST_F(S21MatrixTest, EqualityOperator) {
  s21::Matrix m1(2, 2);
  s21::Matrix m2(2, 2);

  m1(0, 0) = 1.0;
  m2(0, 0) = 1.0;
  m1(0, 1) = 2.0;
  m2(0, 1) = 2.0;

  EXPECT_TRUE(m1 == m2);

  m2(0, 1) = 2.1;
  EXPECT_FALSE(m1 == m2);
}

// Тесты арифметических операций
TEST_F(S21MatrixTest, SumMatrix) {
  s21::Matrix m1(2, 2);
  s21::Matrix m2(2, 2);

  m1(0, 0) = 1.0;
  m2(0, 0) = 2.0;
  m1(0, 1) = 3.0;
  m2(0, 1) = 4.0;

  m1.SumMatrix(m2);

  EXPECT_DOUBLE_EQ(m1(0, 0), 3.0);
  EXPECT_DOUBLE_EQ(m1(0, 1), 7.0);
}

TEST_F(S21MatrixTest, SumMatrixInvalidSize) {
  s21::Matrix m1(2, 2);
  s21::Matrix m2(3, 3);

  EXPECT_THROW(m1.SumMatrix(m2), std::invalid_argument);
}

TEST_F(S21MatrixTest, AdditionOperator) {
  s21::Matrix m1(2, 2);
  s21::Matrix m2(2, 2);

  m1(0, 0) = 1.0;
  m2(0, 0) = 2.0;

  s21::Matrix result = m1 + m2;
  EXPECT_DOUBLE_EQ(result(0, 0), 3.0);
}

TEST_F(S21MatrixTest, SubMatrix) {
  s21::Matrix m1(2, 2);
  s21::Matrix m2(2, 2);

  m1(0, 0) = 5.0;
  m2(0, 0) = 2.0;
  m1(0, 1) = 3.0;
  m2(0, 1) = 1.0;

  m1.SubMatrix(m2);

  EXPECT_DOUBLE_EQ(m1(0, 0), 3.0);
  EXPECT_DOUBLE_EQ(m1(0, 1), 2.0);
}

TEST_F(S21MatrixTest, SubtractionOperator) {
  s21::Matrix m1(2, 2);
  s21::Matrix m2(2, 2);

  m1(0, 0) = 5.0;
  m2(0, 0) = 2.0;

  s21::Matrix result = m1 - m2;
  EXPECT_DOUBLE_EQ(result(0, 0), 3.0);
}

TEST_F(S21MatrixTest, MulNumber) {
  s21::Matrix m(2, 2);
  m(0, 0) = 2.0;
  m(0, 1) = 4.0;

  m.MulNumber(3.0);

  EXPECT_DOUBLE_EQ(m(0, 0), 6.0);
  EXPECT_DOUBLE_EQ(m(0, 1), 12.0);
}

TEST_F(S21MatrixTest, MulMatrix) {
  s21::Matrix m1(2, 3);
  s21::Matrix m2(3, 2);

  // m1 = [1 2 3]
  //      [4 5 6]
  m1(0, 0) = 1;
  m1(0, 1) = 2;
  m1(0, 2) = 3;
  m1(1, 0) = 4;
  m1(1, 1) = 5;
  m1(1, 2) = 6;

  // m2 = [7 8]
  //      [9 10]
  //      [11 12]
  m2(0, 0) = 7;
  m2(0, 1) = 8;
  m2(1, 0) = 9;
  m2(1, 1) = 10;
  m2(2, 0) = 11;
  m2(2, 1) = 12;

  m1.MulMatrix(m2);

  EXPECT_EQ(m1.GetRows(), 2);
  EXPECT_EQ(m1.GetCols(), 2);
  EXPECT_DOUBLE_EQ(m1(0, 0), 58);   // 1*7 + 2*9 + 3*11
  EXPECT_DOUBLE_EQ(m1(0, 1), 64);   // 1*8 + 2*10 + 3*12
  EXPECT_DOUBLE_EQ(m1(1, 0), 139);  // 4*7 + 5*9 + 6*11
  EXPECT_DOUBLE_EQ(m1(1, 1), 154);  // 4*8 + 5*10 + 6*12
}

TEST_F(S21MatrixTest, MultiplicationOperatorMatrix) {
  s21::Matrix m1(2, 3);
  s21::Matrix m2(3, 2);

  m1(0, 0) = 1;
  m2(0, 0) = 2;

  s21::Matrix result = m1 * m2;
  EXPECT_EQ(result.GetRows(), 2);
  EXPECT_EQ(result.GetCols(), 2);
}

TEST_F(S21MatrixTest, ScalarMultiplication) {
  s21::Matrix m(2, 2);
  m(0, 0) = 2.0;

  s21::Matrix result1 = m * 3.0;
  s21::Matrix result2 = 3.0 * m;

  EXPECT_DOUBLE_EQ(result1(0, 0), 6.0);
  EXPECT_DOUBLE_EQ(result2(0, 0), 6.0);
}

TEST_F(S21MatrixTest, PlusEqualsOperator) {
  s21::Matrix m1(2, 2);
  s21::Matrix m2(2, 2);

  m1(0, 0) = 1.0;
  m2(0, 0) = 2.0;

  m1 += m2;
  EXPECT_DOUBLE_EQ(m1(0, 0), 3.0);
}

TEST_F(S21MatrixTest, MinusEqualsOperator) {
  s21::Matrix m1(2, 2);
  s21::Matrix m2(2, 2);

  m1(0, 0) = 5.0;
  m2(0, 0) = 2.0;

  m1 -= m2;
  EXPECT_DOUBLE_EQ(m1(0, 0), 3.0);
}

TEST_F(S21MatrixTest, MulEqualsOperatorScalar) {
  s21::Matrix m(2, 2);
  m(0, 0) = 2.0;

  m *= 3.0;
  EXPECT_DOUBLE_EQ(m(0, 0), 6.0);
}

TEST_F(S21MatrixTest, Transpose) {
  s21::Matrix m(2, 3);
  m(0, 0) = 1;
  m(0, 1) = 2;
  m(0, 2) = 3;
  m(1, 0) = 4;
  m(1, 1) = 5;
  m(1, 2) = 6;

  s21::Matrix result = m.Transpose();

  EXPECT_EQ(result.GetRows(), 3);
  EXPECT_EQ(result.GetCols(), 2);
  EXPECT_DOUBLE_EQ(result(0, 0), 1);
  EXPECT_DOUBLE_EQ(result(0, 1), 4);
  EXPECT_DOUBLE_EQ(result(1, 0), 2);
  EXPECT_DOUBLE_EQ(result(1, 1), 5);
  EXPECT_DOUBLE_EQ(result(2, 0), 3);
  EXPECT_DOUBLE_EQ(result(2, 1), 6);
}

TEST_F(S21MatrixTest, Determinant) {
  s21::Matrix m1(1, 1);
  m1(0, 0) = 5.0;
  EXPECT_DOUBLE_EQ(m1.Determinant(), 5.0);

  s21::Matrix m2(2, 2);
  m2(0, 0) = 1;
  m2(0, 1) = 2;
  m2(1, 0) = 3;
  m2(1, 1) = 4;
  EXPECT_DOUBLE_EQ(m2.Determinant(), -2);

  s21::Matrix m3(3, 3);
  m3(0, 0) = 1;
  m3(0, 1) = 2;
  m3(0, 2) = 3;
  m3(1, 0) = 4;
  m3(1, 1) = 5;
  m3(1, 2) = 6;
  m3(2, 0) = 7;
  m3(2, 1) = 8;
  m3(2, 2) = 9;
  EXPECT_DOUBLE_EQ(m3.Determinant(), 0);
}

TEST_F(S21MatrixTest, DeterminantNonSquare) {
  s21::Matrix m(2, 3);
  EXPECT_THROW(m.Determinant(), std::invalid_argument);
}

TEST_F(S21MatrixTest, CalcComplements) {
  s21::Matrix m(2, 2);
  m(0, 0) = 1;
  m(0, 1) = 2;
  m(1, 0) = 3;
  m(1, 1) = 4;

  s21::Matrix result = m.CalcComplements();

  EXPECT_DOUBLE_EQ(result(0, 0), 4);
  EXPECT_DOUBLE_EQ(result(0, 1), -3);
  EXPECT_DOUBLE_EQ(result(1, 0), -2);
  EXPECT_DOUBLE_EQ(result(1, 1), 1);
}

TEST_F(S21MatrixTest, InverseMatrix) {
  s21::Matrix m(2, 2);
  m(0, 0) = 4;
  m(0, 1) = 7;
  m(1, 0) = 2;
  m(1, 1) = 6;

  s21::Matrix result = m.InverseMatrix();

  s21::Matrix identity = m * result;
  EXPECT_NEAR(identity(0, 0), 1.0, 1e-7);
  EXPECT_NEAR(identity(0, 1), 0.0, 1e-7);
  EXPECT_NEAR(identity(1, 0), 0.0, 1e-7);
  EXPECT_NEAR(identity(1, 1), 1.0, 1e-7);
}

TEST_F(S21MatrixTest, InverseMatrixSingular) {
  s21::Matrix m(2, 2);
  m(0, 0) = 1;
  m(0, 1) = 2;
  m(1, 0) = 2;
  m(1, 1) = 4;

  EXPECT_THROW(m.InverseMatrix(), std::runtime_error);
}

TEST_F(S21MatrixTest, SetRowsIncrease) {
  s21::Matrix m(2, 2);
  m(0, 0) = 1;
  m(0, 1) = 2;
  m(1, 0) = 3;
  m(1, 1) = 4;

  m.SetRows(3);

  EXPECT_EQ(m.GetRows(), 3);
  EXPECT_EQ(m.GetCols(), 2);
  EXPECT_DOUBLE_EQ(m(0, 0), 1);
  EXPECT_DOUBLE_EQ(m(0, 1), 2);
  EXPECT_DOUBLE_EQ(m(1, 0), 3);
  EXPECT_DOUBLE_EQ(m(1, 1), 4);
  EXPECT_DOUBLE_EQ(m(2, 0), 0);  // Новая строка должна быть нулевой
  EXPECT_DOUBLE_EQ(m(2, 1), 0);
}

TEST_F(S21MatrixTest, SetRowsDecrease) {
  s21::Matrix m(3, 2);
  m(0, 0) = 1;
  m(0, 1) = 2;
  m(1, 0) = 3;
  m(1, 1) = 4;
  m(2, 0) = 5;
  m(2, 1) = 6;

  m.SetRows(2);

  EXPECT_EQ(m.GetRows(), 2);
  EXPECT_EQ(m.GetCols(), 2);
  EXPECT_DOUBLE_EQ(m(0, 0), 1);
  EXPECT_DOUBLE_EQ(m(0, 1), 2);
  EXPECT_DOUBLE_EQ(m(1, 0), 3);
  EXPECT_DOUBLE_EQ(m(1, 1), 4);
}

TEST_F(S21MatrixTest, SetColsIncrease) {
  s21::Matrix m(2, 2);
  m(0, 0) = 1;
  m(0, 1) = 2;
  m(1, 0) = 3;
  m(1, 1) = 4;

  m.SetCols(3);

  EXPECT_EQ(m.GetRows(), 2);
  EXPECT_EQ(m.GetCols(), 3);
  EXPECT_DOUBLE_EQ(m(0, 0), 1);
  EXPECT_DOUBLE_EQ(m(0, 1), 2);
  EXPECT_DOUBLE_EQ(m(0, 2), 0);  // Новый столбец должен быть нулевым
  EXPECT_DOUBLE_EQ(m(1, 0), 3);
  EXPECT_DOUBLE_EQ(m(1, 1), 4);
  EXPECT_DOUBLE_EQ(m(1, 2), 0);
}

TEST_F(S21MatrixTest, SetInvalidSize) {
  s21::Matrix m(2, 2);
  EXPECT_THROW(m.SetRows(0), std::invalid_argument);
  EXPECT_THROW(m.SetCols(-1), std::invalid_argument);
}

TEST_F(S21MatrixTest, Determinant3x3KnownValue) {
  s21::Matrix m(3, 3);
  m(0, 0) = 1;
  m(0, 1) = 2;
  m(0, 2) = 3;
  m(1, 0) = 4;
  m(1, 1) = 5;
  m(1, 2) = 6;
  m(2, 0) = 7;
  m(2, 1) = 8;
  m(2, 2) = 9;

  double det = m.Determinant();

  EXPECT_DOUBLE_EQ(det, 0.0);
}

TEST_F(S21MatrixTest, MulEqualsOperatorMatrix) {
  s21::Matrix m1(2, 3);
  s21::Matrix m2(3, 2);

  m1(0, 0) = 1;
  m1(0, 1) = 2;
  m1(0, 2) = 3;
  m1(1, 0) = 4;
  m1(1, 1) = 5;
  m1(1, 2) = 6;

  m2(0, 0) = 7;
  m2(0, 1) = 8;
  m2(1, 0) = 9;
  m2(1, 1) = 10;
  m2(2, 0) = 11;
  m2(2, 1) = 12;

  m1 *= m2;

  EXPECT_EQ(m1.GetRows(), 2);
  EXPECT_EQ(m1.GetCols(), 2);
  EXPECT_DOUBLE_EQ(m1(0, 0), 58);
  EXPECT_DOUBLE_EQ(m1(0, 1), 64);
}

TEST_F(S21MatrixTest, MoveAssignmentSelf) {
  s21::Matrix m1(2, 2);
  m1(0, 0) = 1.0;

  s21::Matrix& m_ref = m1;
  m1 = std::move(m_ref);

  EXPECT_EQ(m1.GetRows(), 2);
  EXPECT_EQ(m1.GetCols(), 2);
  EXPECT_DOUBLE_EQ(m1(0, 0), 1.0);
}

TEST_F(S21MatrixTest, CalcComplementsNonSquare) {
  s21::Matrix m(2, 3);

  EXPECT_THROW(m.CalcComplements(), std::invalid_argument);
}

TEST_F(S21MatrixTest, CalcComplements1x1) {
  s21::Matrix m(1, 1);
  m(0, 0) = 5.0;

  s21::Matrix result = m.CalcComplements();

  EXPECT_EQ(result.GetRows(), 1);
  EXPECT_EQ(result.GetCols(), 1);
  EXPECT_DOUBLE_EQ(result(0, 0), 1.0);
}

TEST_F(S21MatrixTest, SetRowsSameSize) {
  s21::Matrix m(2, 2);
  m(0, 0) = 1.0;
  m(1, 1) = 2.0;

  m.SetRows(2);

  EXPECT_EQ(m.GetRows(), 2);
  EXPECT_DOUBLE_EQ(m(0, 0), 1.0);
  EXPECT_DOUBLE_EQ(m(1, 1), 2.0);
}

TEST_F(S21MatrixTest, SetColsSameSize) {
  s21::Matrix m(2, 2);
  m(0, 0) = 1.0;
  m(1, 1) = 2.0;

  m.SetCols(2);

  EXPECT_EQ(m.GetCols(), 2);
  EXPECT_DOUBLE_EQ(m(0, 0), 1.0);
  EXPECT_DOUBLE_EQ(m(1, 1), 2.0);
}

TEST_F(S21MatrixTest, ConstructorInvalidSize) {
  EXPECT_THROW(s21::Matrix m(0, 5), std::invalid_argument);
  EXPECT_THROW(s21::Matrix m(5, 0), std::invalid_argument);
  EXPECT_THROW(s21::Matrix m(-1, 5), std::invalid_argument);
  EXPECT_THROW(s21::Matrix m(5, -1), std::invalid_argument);
  EXPECT_THROW(s21::Matrix m(0), std::invalid_argument);
  EXPECT_THROW(s21::Matrix m(-1), std::invalid_argument);
}

TEST_F(S21MatrixTest, SumMatrixWithInf) {
  s21::Matrix m1(2, 2);
  s21::Matrix m2(2, 2);

  m1(0, 0) = std::numeric_limits<double>::max();
  m2(0, 0) = std::numeric_limits<double>::max();

  EXPECT_THROW(m1.SumMatrix(m2), std::runtime_error);
}

TEST_F(S21MatrixTest, SumMatrixWithNaN) {
  s21::Matrix m1(2, 2);
  s21::Matrix m2(2, 2);

  m1(0, 0) = std::numeric_limits<double>::quiet_NaN();
  m2(0, 0) = 1.0;

  EXPECT_THROW(m1.SumMatrix(m2), std::runtime_error);
}

TEST_F(S21MatrixTest, SubMatrixWithInf) {
  s21::Matrix m1(2, 2);
  s21::Matrix m2(2, 2);

  m1(0, 0) = std::numeric_limits<double>::lowest();
  m2(0, 0) = std::numeric_limits<double>::max();

  EXPECT_THROW(m1.SubMatrix(m2), std::runtime_error);
}

TEST_F(S21MatrixTest, MulNumberWithInf) {
  s21::Matrix m(2, 2);
  m(0, 0) = std::numeric_limits<double>::max();

  EXPECT_THROW(m.MulNumber(std::numeric_limits<double>::max()),
               std::runtime_error);
}

TEST_F(S21MatrixTest, MulNumberWithNaN) {
  s21::Matrix m(2, 2);
  m(0, 0) = 1.0;

  EXPECT_THROW(m.MulNumber(std::numeric_limits<double>::quiet_NaN()),
               std::runtime_error);
}

TEST_F(S21MatrixTest, MulMatrixInvalidSize) {
  s21::Matrix m1(2, 3);
  s21::Matrix m2(2, 2);

  EXPECT_THROW(m1.MulMatrix(m2), std::invalid_argument);
}

TEST_F(S21MatrixTest, MulMatrixWithInf) {
  s21::Matrix m1(2, 2);
  s21::Matrix m2(2, 2);

  m1(0, 0) = std::numeric_limits<double>::max();
  m2(0, 0) = std::numeric_limits<double>::max();

  EXPECT_THROW(m1.MulMatrix(m2), std::runtime_error);
}

TEST_F(S21MatrixTest, MulEqualsOperatorInvalidSize) {
  s21::Matrix m1(2, 3);
  s21::Matrix m2(2, 2);

  EXPECT_THROW(m1 *= m2, std::invalid_argument);
}

TEST_F(S21MatrixTest, SumMatrixInvalidSizeDetailed) {
  s21::Matrix m1(2, 2);
  s21::Matrix m2(3, 3);

  EXPECT_THROW(m1.SumMatrix(m2), std::invalid_argument);
}

TEST_F(S21MatrixTest, SubMatrixInvalidSizeDetailed) {
  s21::Matrix m1(2, 2);
  s21::Matrix m2(3, 3);

  EXPECT_THROW(m1.SubMatrix(m2), std::invalid_argument);
}

TEST_F(S21MatrixTest, PlusEqualsInvalidSize) {
  s21::Matrix m1(2, 2);
  s21::Matrix m2(3, 3);

  EXPECT_THROW(m1 += m2, std::invalid_argument);
}

TEST_F(S21MatrixTest, MinusEqualsInvalidSize) {
  s21::Matrix m1(2, 2);
  s21::Matrix m2(3, 3);

  EXPECT_THROW(m1 -= m2, std::invalid_argument);
}

TEST_F(S21MatrixTest, MulMatrixResultNaN) {
  s21::Matrix m1(2, 2);
  s21::Matrix m2(2, 2);

  m1(0, 0) = 0.0;
  m1(0, 1) = 1.0;
  m2(0, 0) = 1.0;
  m2(1, 0) = 0.0;

  EXPECT_NO_THROW(m1.MulMatrix(m2));
}

TEST_F(S21MatrixTest, AllocateMemoryZeroSize) {
  EXPECT_THROW(s21::Matrix m(0, 0), std::invalid_argument);
}

TEST_F(S21MatrixTest, ConstAccessOperatorOutOfRange) {
  const s21::Matrix m(2, 2);
  EXPECT_THROW(m(-1, 0), std::out_of_range);
  EXPECT_THROW(m(0, -1), std::out_of_range);
  EXPECT_THROW(m(2, 0), std::out_of_range);
  EXPECT_THROW(m(0, 2), std::out_of_range);
  EXPECT_THROW(m(5, 5), std::out_of_range);
}

int main(int argc, char** argv) {
  ::testing::InitGoogleTest(&argc, argv);
  return RUN_ALL_TESTS();
}