#ifndef MATRIX_OOP_H
#define MATRIX_OOP_H

#include <cmath>
#include <iostream>
#include <stdexcept>

class Matrix {
 private:
  // Attributes
  int rows_, cols_;  // Rows and columns
  double** matrix_;  // Pointer to the memory where the matrix is allocated
  const double EPS{1e-6};

  // Приватная функция для создания матрицы
  void CreateMatrix(int rows, int cols);

  // Приватная функция для пересоздания матрицы
  void ResizeMatrix(int new_rows, int new_cols);

  // Приватная функция для получение минора
  Matrix GetMinor(int row, int col) const;

 public:
  // Базовый конструктор
  Matrix();

  // Параметризированный конструктор
  Matrix(int rows, int cols);

  // Конструктор копирования
  Matrix(const Matrix& other);

  // Конструктор переноса
  Matrix(Matrix&& other);

  // Деструктор
  ~Matrix();

  // methods
  // Проверяет матрицы на равенство между собой
  bool EqMatrix(const Matrix& other);

  // Прибавляет вторую матрицу к текущей
  void SumMatrix(const Matrix& other);

  // Вычитает из текущей матрицы другую
  void SubMatrix(const Matrix& other);

  // Умножает текущую матрицу на число
  void MulNumber(const double num);

  // Умножает текущую матрицу на вторую
  void MulMatrix(const Matrix& other);

  // Создает новую транспонированную матрицу из текущей и возвращает ее
  Matrix Transpose();

  // Вычисляет матрицу алгебраических дополнений текущей матрицы и возвращает ее
  Matrix CalcComplements();

  // Вычисляет и возвращает определитель текущей матрицы
  double Determinant();

  //Вычисляет и возвращает обратную матрицу
  Matrix InverseMatrix();

  // Accessor and Mutator

  int GetRows() const;     // Accessor для поля rows_
  void SetRows(int rows);  // Mutator для поля rows_
  int GetCols() const;     // Accessor для поля cols_
  void SetCols(int cols);  // Mutator для поля cols_

  // operators

  Matrix operator+(const Matrix& other);
  Matrix operator-(const Matrix& other);
  Matrix& operator=(const Matrix& other);
  Matrix& operator=(Matrix&& other);
  Matrix operator*(const double num);
  friend Matrix operator*(const double num, Matrix& matrix);
  Matrix operator*(const Matrix& other);
  bool operator==(const Matrix& other);
  Matrix& operator+=(const Matrix& other);
  Matrix& operator-=(const Matrix& other);
  Matrix& operator*=(const Matrix& other);
  Matrix& operator*=(double num);
  double& operator()(int i, int j);
};

#endif  // MATRIX_OOP_H
