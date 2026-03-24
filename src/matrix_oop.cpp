#include "matrix_oop.h"

void Matrix::CreateMatrix(int rows, int cols) {
  matrix_ = new double*[rows];
  for (int i = 0; i < rows; ++i) {
    matrix_[i] = new double[cols]();  // Инициализация нулями
  }
}

Matrix::Matrix() : rows_(3), cols_(3) { CreateMatrix(rows_, cols_); }

Matrix::Matrix(int rows, int cols) {
  if (rows <= 0 || cols <= 0) {
    throw std::invalid_argument(
        "Number of rows and columns must be greater than zero");
  }
  rows_ = rows;
  cols_ = cols;
  CreateMatrix(rows, cols);
}

Matrix::Matrix(const Matrix& other)
    : rows_(other.rows_), cols_(other.cols_) {
  CreateMatrix(rows_, cols_);

  for (int i = 0; i < rows_; ++i) {
    for (int j = 0; j < cols_; ++j) {
      matrix_[i][j] = other.matrix_[i][j];
    }
  }
}

Matrix::Matrix(Matrix&& other)
    : rows_(other.rows_), cols_(other.cols_), matrix_(other.matrix_) {
  other.rows_ = 0;
  other.cols_ = 0;
  other.matrix_ = nullptr;
}

int Matrix::GetRows() const { return this->rows_; }
int Matrix::GetCols() const { return this->cols_; }

void Matrix::SetRows(int rows) {
  if (rows < 1) {
    throw std::invalid_argument("Number of rows must be greater than 0");
  }
  ResizeMatrix(rows, cols_);
}

void Matrix::SetCols(int cols) {
  if (cols < 1) {
    throw std::invalid_argument("Number of columns must be greater than 0");
  }
  ResizeMatrix(rows_, cols);
}

void Matrix::ResizeMatrix(int new_rows, int new_cols) {
  Matrix new_matrix(new_rows, new_cols);
  for (int i = 0; i < std::min(rows_, new_rows); ++i) {
    for (int j = 0; j < std::min(cols_, new_cols); ++j) {
      new_matrix.matrix_[i][j] = matrix_[i][j];
    }
  }
  *this = std::move(new_matrix);
}

Matrix::~Matrix() {
  if (matrix_ != nullptr) {
    for (int i = 0; i < rows_; ++i) {
      delete[] matrix_[i];
    }
    delete[] matrix_;
  }
  rows_ = 0;
  cols_ = 0;
}

bool Matrix::EqMatrix(const Matrix& other) {
  bool result = true;
  if (rows_ != other.rows_ || cols_ != other.cols_) {
    result = false;
  }

  for (int i = 0; result && i < rows_; ++i) {
    for (int j = 0; result && j < cols_; ++j) {
      if (fabs(matrix_[i][j] - other.matrix_[i][j]) > EPS) {
        result = false;
      }
    }
  }

  return result;
}

void Matrix::SumMatrix(const Matrix& other) {
  if (rows_ != other.rows_ || cols_ != other.cols_) {
    throw std::invalid_argument(
        "Matrices must have the same dimensions for addition.");
  }

  for (int i = 0; i < rows_; ++i) {
    for (int j = 0; j < cols_; ++j) {
      matrix_[i][j] += other.matrix_[i][j];
    }
  }
}

void Matrix::SubMatrix(const Matrix& other) {
  if (rows_ != other.rows_ || cols_ != other.cols_) {
    throw std::invalid_argument(
        "Matrices must have the same dimensions for addition.");
  }

  for (int i = 0; i < rows_; ++i) {
    for (int j = 0; j < cols_; ++j) {
      matrix_[i][j] -= other.matrix_[i][j];
    }
  }
}

void Matrix::MulNumber(const double num) {
  for (int i = 0; i < rows_; ++i) {
    for (int j = 0; j < cols_; ++j) {
      matrix_[i][j] *= num;
    }
  }
}

void Matrix::MulMatrix(const Matrix& other) {
  if (cols_ != other.rows_) {
    throw std::invalid_argument(
        "The number of columns of the first matrix must be equal to the number "
        "of rows of the second matrix.");
  }

  Matrix result(rows_, other.cols_);

  for (int i = 0; i < rows_; ++i) {
    for (int j = 0; j < other.cols_; ++j) {
      result.matrix_[i][j] = 0;
      for (int k = 0; k < cols_; ++k) {
        result.matrix_[i][j] += matrix_[i][k] * other.matrix_[k][j];
      }
    }
  }

  *this = std::move(result);
}

Matrix Matrix::Transpose() {
  Matrix result(cols_, rows_);

  for (int i = 0; i < rows_; ++i) {
    for (int j = 0; j < cols_; ++j) {
      result.matrix_[j][i] = matrix_[i][j];
    }
  }

  return result;
}

Matrix Matrix::GetMinor(int row, int col) const {
  Matrix minor(rows_ - 1, cols_ - 1);

  for (int i = 0, minor_i = 0; i < rows_; ++i) {
    if (i == row) continue;

    for (int j = 0, minor_j = 0; j < cols_; ++j) {
      if (j == col) continue;

      minor.matrix_[minor_i][minor_j] = matrix_[i][j];
      minor_j++;
    }
    minor_i++;
  }

  return minor;
}

double Matrix::Determinant() {
  if (rows_ != cols_) {
    throw std::invalid_argument(
        "Determinant can only be calculated for square matrices.");
  }

  if (rows_ == 1) {
    return matrix_[0][0];
  }

  if (rows_ == 2) {
    return matrix_[0][0] * matrix_[1][1] - matrix_[0][1] * matrix_[1][0];
  }

  double det = 0.0;

  for (int j = 0; j < cols_; ++j) {
    Matrix minor = GetMinor(0, j);
    double sign = (j % 2 == 0) ? 1.0 : -1.0;
    det += sign * matrix_[0][j] * minor.Determinant();
  }

  return det;
}

Matrix Matrix::CalcComplements() {
  if (rows_ != cols_) {
    throw std::invalid_argument(
        "Complements can only be calculated for square matrices.");
  }

  Matrix result(rows_, cols_);

  for (int i = 0; i < rows_; ++i) {
    for (int j = 0; j < cols_; ++j) {
      Matrix minor = GetMinor(i, j);
      double sign = ((i + j) % 2 == 0) ? 1.0 : -1.0;
      result.matrix_[i][j] = sign * minor.Determinant();
    }
  }

  return result;
}

Matrix Matrix::InverseMatrix() {
  if (rows_ != cols_) {
    throw std::invalid_argument(
        "Inverse matrix can only be calculated for square matrices.");
  }

  double det = this->Determinant();
  if (det == 0) {
    throw std::invalid_argument(
        "Inverse matrix does not exist for singular matrices (determinant is "
        "zero).");
  }

  Matrix complements = this->CalcComplements();
  Matrix transposed = complements.Transpose();

  for (int i = 0; i < transposed.rows_; ++i) {
    for (int j = 0; j < transposed.cols_; ++j) {
      transposed.matrix_[i][j] /= det;
    }
  }

  return transposed;
}

Matrix Matrix::operator+(const Matrix& other) {
  Matrix result(*this);
  result.SumMatrix(other);
  return result;
}

Matrix Matrix::operator-(const Matrix& other) {
  Matrix result(*this);
  result.SubMatrix(other);
  return result;
}

Matrix Matrix::operator*(const double num) {
  Matrix result(*this);
  result.MulNumber(num);
  return result;
}

Matrix operator*(const double num, Matrix& matrix) {
  Matrix result(matrix.GetRows(), matrix.GetCols());
  for (int i = 0; i < matrix.GetRows(); ++i) {
    for (int j = 0; j < matrix.GetCols(); ++j) {
      result(i, j) = matrix(i, j) * num;
    }
  }
  return result;
}

Matrix Matrix::operator*(const Matrix& other) {
  Matrix result(*this);
  result.MulMatrix(other);
  return result;
}

bool Matrix::operator==(const Matrix& other) { return EqMatrix(other); }

Matrix& Matrix::operator=(const Matrix& other) {
  if (this != &other) {
    for (int i = 0; i < rows_; ++i) {
      delete[] matrix_[i];
    }
    delete[] matrix_;

    rows_ = other.rows_;
    cols_ = other.cols_;

    matrix_ = new double*[rows_];
    for (int i = 0; i < rows_; ++i) {
      matrix_[i] = new double[cols_];
      for (int j = 0; j < cols_; ++j) {
        matrix_[i][j] = other.matrix_[i][j];
      }
    }
  }
  return *this;
}

Matrix& Matrix::operator=(Matrix&& other) {
  if (this != &other) {
    if (matrix_ != nullptr) {
      for (int i = 0; i < rows_; ++i) {
        delete[] matrix_[i];
      }
      delete[] matrix_;
    }

    rows_ = other.rows_;
    cols_ = other.cols_;
    matrix_ = other.matrix_;

    other.rows_ = 0;
    other.cols_ = 0;
    other.matrix_ = nullptr;
  }
  return *this;
}

Matrix& Matrix::operator+=(const Matrix& other) {
  SumMatrix(other);
  return *this;
}

Matrix& Matrix::operator-=(const Matrix& other) {
  SubMatrix(other);
  return *this;
}

Matrix& Matrix::operator*=(const Matrix& other) {
  MulMatrix(other);
  return *this;
}

Matrix& Matrix::operator*=(double num) {
  MulNumber(num);
  return *this;
}

double& Matrix::operator()(int i, int j) {
  if (i < 0 || i >= rows_ || j < 0 || j >= cols_) {
    throw std::out_of_range("Matrix indices are out of range");
  }
  return matrix_[i][j];
}
