#include <vector>
#include <stdexcept>
#include <cmath>

class S21Matrix {
public:
    S21Matrix(int rows, int columns);
    ~S21Matrix() = default;

    bool EqMatrix(const S21Matrix& other) const;
    void SumMatrix(const S21Matrix& other);
    void SubMatrix(const S21Matrix& other);
    void MulNumber(double num);
    void MulMatrix(const S21Matrix& other);
    S21Matrix Transpose() const;
    S21Matrix CalcComplements() const;
    double Determinant() const;
    S21Matrix InverseMatrix() const;

    double& operator()(int row, int col);
    const double& operator()(int row, int col) const;

private:
    int rows;
    int columns;
    std::vector<std::vector<double>> matrix;

    void checkDimensions(const S21Matrix& other) const;
    S21Matrix getMinor(int row, int col) const;
};

S21Matrix::S21Matrix(int rows, int columns) : rows(rows), columns(columns) {
    matrix.resize(rows, std::vector<double>(columns, 0.0));
}

bool S21Matrix::EqMatrix(const S21Matrix& other) const {
    if (rows != other.rows || columns != other.columns) return false;
    for (int i = 0; i < rows; ++i) {
        for (int j = 0; j < columns; ++j) {
            if (matrix[i][j] != other.matrix[i][j]) return false;
        }
    }
    return true;
}

void S21Matrix::SumMatrix(const S21Matrix& other) {
    checkDimensions(other);
    for (int i = 0; i < rows; ++i) {
        for (int j = 0; j < columns; ++j) {
            matrix[i][j] += other.matrix[i][j];
        }
    }
}

void S21Matrix::SubMatrix(const S21Matrix& other) {
    checkDimensions(other);
    for (int i = 0; i < rows; ++i) {
        for (int j = 0; j < columns; ++j) {
            matrix[i][j] -= other.matrix[i][j];
        }
    }
}

void S21Matrix::MulNumber(double num) {
    for (int i = 0; i < rows; ++i) {
        for (int j = 0; j < columns; ++j) {
            matrix[i][j] *= num;
        }
    }
}

void S21Matrix::MulMatrix(const S21Matrix& other) {
    if (columns != other.rows) {
        throw std::invalid_argument("Matrix dimensions do not match for multiplication.");
    }
    S21Matrix result(rows, other.columns);
    for (int i = 0; i < rows; ++i) {
        for (int j = 0; j < other.columns; ++j) {
            for (int k = 0; k < columns; ++k) {
                result(i, j) += matrix[i][k] * other.matrix[k][j];
            }
        }
    }
    *this = result;
}

S21Matrix S21Matrix::Transpose() const {
    S21Matrix result(columns, rows);
    for (int i = 0; i < rows; ++i) {
        for (int j = 0; j < columns; ++j) {
            result(j, i) = matrix[i][j];
        }
    }
    return result;
}

S21Matrix S21Matrix::CalcComplements() const {
    if (rows != columns) {
        throw std::invalid_argument("Matrix must be square to calculate complements.");
    }
    S21Matrix complements(rows, columns);
    for (int i = 0; i < rows; ++i) {
        for (int j = 0; j < columns; ++j) {
            complements(i, j) = getMinor(i, j).Determinant();
        }
    }
    return complements;
}

double S21Matrix::Determinant() const {
    if (rows != columns) {
        throw std::invalid_argument("Matrix must be square to calculate determinant.");
    }
    // Implement determinant calculation (e.g., using recursion or LU decomposition)
}

S21Matrix S21Matrix::InverseMatrix() const {
    if (rows != columns) {
        throw std::invalid_argument("Matrix must be square to calculate inverse.");
    }
    double det = Determinant();
    if (det == 0) {
        throw std::runtime_error("Matrix is singular and cannot be inverted.");
    }
    S21Matrix complements = CalcComplements();
    return complements.Transpose() * (1.0 / det);
}

double& S21Matrix::operator()(int row, int col) {
    return matrix[row][col];
}

const double& S21Matrix::operator()(int row, int col) const {
    return matrix[row][col];
}

void S21Matrix::checkDimensions(const S21Matrix& other) const {
    if (rows != other.rows || columns != other.columns) {
        throw std::invalid_argument("Matrix dimensions do not match.");
    }
}

S21Matrix S21Matrix::getMinor(int row, int col) const {
    S21Matrix minor(rows - 1, columns - 1);
    for (int i = 0, mi = 0; i < rows; ++i) {
        for (int j = 0, mj = 0; j < columns; ++j) {
            if (i != row && j != col) {
                minor(mi, mj++) = matrix[i][j];
                if (mj == minor.columns) {
                    mj = 0;
                    mi++;
                }
            }
        }
    }
    return minor;
}

#include <iostream>
#include <stdexcept>

class S21Matrix {
private:
    int rows_;
    int cols_;
    double **matrix_;

public:
    // Конструктор
    S21Matrix(int rows, int cols) : rows_(rows), cols_(cols) {
        matrix_ = new double*[rows_];
        for (int i = 0; i < rows_; ++i) {
            matrix_[i] = new double[cols_]();
        }
    }

    // Деструктор
    ~S21Matrix() {
        for (int i = 0; i < rows_; ++i) {
            delete[] matrix_[i];
        }
        delete[] matrix_;
    }

    // Перегрузка оператора сложения
    S21Matrix operator+(const S21Matrix& other) const {
        if (rows_ != other.rows_ || cols_ != other.cols_) {
            throw std::invalid_argument("Matrices must have the same dimensions for addition.");
        }
        S21Matrix result(rows_, cols_);
        for (int i = 0; i < rows_; ++i) {
            for (int j = 0; j < cols_; ++j) {
                result.matrix_[i][j] = matrix_[i][j] + other.matrix_[i][j];
            }
        }
        return result;
    }

    // Перегрузка оператора вычитания
    S21Matrix operator-(const S21Matrix& other) const {
        if (rows_ != other.rows_ || cols_ != other.cols_) {
            throw std::invalid_argument("Matrices must have the same dimensions for subtraction.");
        }
        S21Matrix result(rows_, cols_);
        for (int i = 0; i < rows_; ++i) {
            for (int j = 0; j < cols_; ++j) {
                result.matrix_[i][j] = matrix_[i][j] - other.matrix_[i][j];
            }
        }
        return result;
    }

    // Перегрузка оператора умножения (матрица на матрицу)
    S21Matrix operator*(const S21Matrix& other) const {
        if (cols_ != other.rows_) {
            throw std::invalid_argument("Number of columns of the first matrix must equal the number of rows of the second matrix.");
        }
        S21Matrix result(rows_, other.cols_);
        for (int i = 0; i < rows_; ++i) {
            for (int j = 0; j < other.cols_; ++j) {
                for (int k = 0; k < cols_; ++k) {
                    result.matrix_[i][j] += matrix_[i][k] * other.matrix_[k][j];
                }
            }
        }
        return result;
    }

    // Перегрузка оператора умножения (матрица на число)
    S21Matrix operator*(double scalar) const {
        S21Matrix result(rows_, cols_);
        for (int i = 0; i < rows_; ++i) {
            for (int j = 0; j < cols_; ++j) {
                result.matrix_[i][j] = matrix_[i][j] * scalar;
            }
        }
        return result;
    }

    // Перегрузка оператора равенства
    bool operator==(const S21Matrix& other) const {
        if (rows_ != other.rows_ || cols_ != other.cols_) {
            return false;
        }
        for (int i = 0; i < rows_; ++i) {
            for (int j = 0; j < cols_; ++j) {
                if (matrix_[i][j] != other.matrix_[i][j]) {
                    return false;
                }
            }
        }
        return true;
    }

    // Перегрузка оператора присваивания
    S21Matrix& operator=(const S21Matrix& other) {
        if (this == &other) {
            return *this; // Защита от самоприсваивания
        }
        // Освобождение старых ресурсов
        for (int i = 0; i < rows_; ++i) {
            delete[] matrix_[i];
        }
        delete[] matrix_;

        // Копирование данных
        rows_ = other.rows_;
        cols_ = other.cols_;
        matrix_ = new double*[rows_];
        for (int i = 0; i < rows_; ++i) {
            matrix_[i] = new double[cols_];
            for (int j = 0; j < cols_; ++j) {
                matrix_[i][j] = other.matrix_[i][j];
            }
        }
        return *this;
    }

    // Перегрузка оператора присваивания сложения
    S21Matrix& operator+=(const S21Matrix& other) {
        if (rows_ != other.rows_ || cols_ != other.cols_) {
            throw std::invalid_argument("Matrices must have the same dimensions for addition.");
        }
        for (int i = 0; i < rows_; ++i) {
            for (int j = 0; j < cols_; ++j) {
                matrix_[i][j] += other.matrix_[i][j];
            }
        }
        return *this;
    }

    // Перегрузка оператора присваивания вычитания
    S21Matrix& operator-=(const S21Matrix& other) {
        if (rows_ != other.rows_ || cols_ != other.cols_) {
            throw std::invalid_argument("Matrices must have the same dimensions for subtraction.");
        }
        for (int i = 0; i < rows_; ++i) {
            for (int j = 0; j < cols_; ++j) {
                matrix_[i][j] -= other.matrix_[i][j];
            }
        }
        return *this;
    }

    // Перегрузка оператора присваивания умножения
    S21Matrix& operator*=(const S21Matrix& other) {
        if (cols_ != other.rows_) {
            throw std::invalid_argument("Number of columns of the first matrix must equal the number of rows of the second matrix.");
        }
        S21Matrix result(rows_, other.cols_);
        for (int i = 0; i < rows_; ++i) {
            for (int j = 0; j < other.cols_; ++j) {
                for (int k = 0; k < cols_; ++k) {
                    result.matrix_[i][j] += matrix_[i][k] * other.matrix_[k][j];
                }
            }
        }
        *this = result;
        return *this;
    }

    // Перегрузка оператора индексации
    double& operator()(int i, int j) {
        if (i < 0 || i >= rows_ || j < 0 || j >= cols_) {
            throw std::out_of_range("Index out of bounds.");
        }
        return matrix_[i][j];
    }

    const double& operator()(int i, int j) const {
        if (i < 0 || i >= rows_ || j < 0 || j >= cols_) {
            throw std::out_of_range("Index out of bounds.");
        }
        return matrix_[i][j];
    }

    // Метод для вывода матрицы на экран
    void print() const {
        for (int i = 0; i < rows_; ++i) {
            for (int j = 0; j < cols_; ++j) {
                std::cout << matrix_[i][j] << " ";
            }
            std::cout << std::endl;
        }
    }
};

int main() {
    S21Matrix mat1(2, 2);
    S21Matrix mat2(2, 2);

    mat1(0, 0) = 1; mat1(0, 1) = 2;
    mat1(1, 0) = 3; mat1(1, 1) = 4;

    mat2(0, 0) = 5; mat2(0, 1) = 6;
    mat2(1, 0) = 7; mat2(1, 1) = 8;

    S21Matrix result = mat1 + mat2;

    std::cout << "Result of addition:" << std::endl;
    result.print();

    return 0;
}

