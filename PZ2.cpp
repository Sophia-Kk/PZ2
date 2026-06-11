#include <iostream>
#include <cmath>
#include <cstdlib>

class Matrix3x3 {
private:
    int data[3][3];

public:
    Matrix3x3() {
        for (int i = 0; i < 3; ++i) {
            for (int j = 0; j < 3; ++j) {
                data[i][j] = 0;
            }
        }
    }

    Matrix3x3(int arr[3][3]) {
        for (int i = 0; i < 3; ++i) {
            for (int j = 0; j < 3; ++j) {
                data[i][j] = arr[i][j];
            }
        }
    }

    Matrix3x3(const Matrix3x3& other) {
        for (int i = 0; i < 3; ++i) {
            for (int j = 0; j < 3; ++j) {
                data[i][j] = other.data[i][j];
            }
        }
    }

    int& operator()(int row, int col) {
        if (row >= 0 && row < 3 && col >= 0 && col < 3) {
            return data[row][col];
        }
        std::abort();
    }

    int operator()(int row, int col) const {
        if (row >= 0 && row < 3 && col >= 0 && col < 3) {
            return data[row][col];
        }
        std::abort();
    }

    Matrix3x3& operator=(const Matrix3x3& other) {
        if (this != &other) {
            for (int i = 0; i < 3; ++i) {
                for (int j = 0; j < 3; ++j) {
                    data[i][j] = other.data[i][j];
                }
            }
        }
        return *this;
    }

    Matrix3x3 operator+(const Matrix3x3& other) const {
        Matrix3x3 result;
        for (int i = 0; i < 3; ++i) {
            for (int j = 0; j < 3; ++j) {
                result.data[i][j] = data[i][j] + other.data[i][j];
            }
        }
        return result;
    }

    Matrix3x3 operator*(const Matrix3x3& other) const {
        Matrix3x3 result;
        for (int i = 0; i < 3; ++i) {
            for (int j = 0; j < 3; ++j) {
                result.data[i][j] = 0;
                for (int k = 0; k < 3; ++k) {
                    result.data[i][j] += data[i][k] * other.data[k][j];
                }
            }
        }
        return result;
    }

    Matrix3x3 operator*(int num) const {
        Matrix3x3 result;
        for (int i = 0; i < 3; ++i) {
            for (int j = 0; j < 3; ++j) {
                result.data[i][j] = data[i][j] * num;
            }
        }
        return result;
    }

    int operator*() const {
        return data[0][0] * (data[1][1] * data[2][2] - data[1][2] * data[2][1])
             - data[0][1] * (data[1][0] * data[2][2] - data[1][2] * data[2][0])
             + data[0][2] * (data[1][0] * data[2][1] - data[1][1] * data[2][0]);
    }

    Matrix3x3 operator!() const {
        Matrix3x3 result;
        for (int i = 0; i < 3; ++i) {
            for (int j = 0; j < 3; ++j) {
                result.data[i][j] = data[j][i];
            }
        }
        return result;
    }

    bool operator==(const Matrix3x3& other) const {
        for (int i = 0; i < 3; ++i) {
            for (int j = 0; j < 3; ++j) {
                if (data[i][j] != other.data[i][j]) {
                    return false;
                }
            }
        }
        return true;
    }

    bool operator!=(const Matrix3x3& other) const {
        return !(*this == other);
    }

    operator bool() const {
        for (int i = 0; i < 3; ++i) {
            for (int j = 0; j < 3; ++j) {
                if (data[i][j] != 0) {
                    return true;
                }
            }
        }
        return false;
    }

    friend std::istream& operator>>(std::istream& is, Matrix3x3& m) {
        for (int i = 0; i < 3; ++i) {
            for (int j = 0; j < 3; ++j) {
                is >> m.data[i][j];
            }
        }
        return is;
    }

    friend std::ostream& operator<<(std::ostream& os, const Matrix3x3& m) {
        for (int i = 0; i < 3; ++i) {
            for (int j = 0; j < 3; ++j) {
                os << m.data[i][j] << " ";
            }
            if (i < 2) os << "\n";
        }
        return os;
    }
};

int main() {
    int initArr[3][3] = {
        {1, 2, 3},
        {4, 5, 6},
        {7, 8, 9}
    };

    Matrix3x3 m1(initArr);
    Matrix3x3 m2;

    std::cout << "m1:\n" << m1 << "\n\n";

    std::cout << "input m2 (9 ints):\n";
    std::cin >> m2;
    std::cout << "\nm2:\n" << m2 << "\n\n";

    Matrix3x3 m3 = m1 + m2;
    std::cout << "m1 + m2:\n" << m3 << "\n\n";

    Matrix3x3 m4 = m1 * m2;
    std::cout << "m1 * m2:\n" << m4 << "\n\n";

    Matrix3x3 m5 = m1 * 2;
    std::cout << "m1 * 2:\n" << m5 << "\n\n";

    std::cout << "det(m1): " << *m1 << "\n\n";

    Matrix3x3 m6 = !m1;
    std::cout << "transpose(m1):\n" << m6 << "\n\n";

    std::cout << "m1 == m2: " << (m1 == m2) << "\n";
    std::cout << "m1 != m2: " << (m1 != m2) << "\n";
    std::cout << "bool(m1): " << bool(m1) << "\n\n";

    m1(0, 0) = 100;
    std::cout << "m1(0,0) = 100:\n" << m1 << "\n";

    return 0;
}
