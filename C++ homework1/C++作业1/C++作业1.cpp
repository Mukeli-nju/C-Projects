// C++作业1.cpp: 定义应用程序的入口点。
//

#include "C++作业1.h"

using namespace std;

#include <assert.h>
#include <cstring>
#include <utility>
// 必要的头文件

// template.c
class Vector
{
public:
    // 111 定义非法向量，这里用0向量表示
    // 该向量用于在计算存在错误时，返回该向量，以代表存在错误
    static Vector INVALID_VECTOR;

public:
    // Vector类构造函数.
    Vector(): _length(0), _data(nullptr) {  }
    Vector(int length): _length(length), _data(new double[length]()) { }
    Vector(int length, const double data[]): _length(length), _data(new double[length]) {
        memcpy(_data, data, length * sizeof(double));
    }
    Vector(int length, const double data) : _length(length), _data(new double[length]) { 
        for (int i = 0; i < length; ++i) {
            _data[i] = data;
    } }

    // 遵循五位一体原则：析构、拷贝构造、拷贝赋值、移动构造、移动赋值
    Vector(const Vector& rhs) : _length(rhs._length), _data(nullptr) {
        if (_length > 0) {
            _data = new double[_length];
            memcpy(_data, rhs._data, _length * sizeof(double));
        }
    }
    Vector(Vector&& rhs) noexcept : _length(rhs._length), _data(rhs._data) {
        rhs._length = 0;
        rhs._data = nullptr;
    }
    Vector& operator=(const Vector& rhs) {
        if (this != &rhs) {
            Vector tmp(rhs);
            std::swap(_length, tmp._length);
            std::swap(_data, tmp._data);
        }
        return *this;
    }
    Vector& operator=(Vector&& rhs) noexcept {
        if (this != &rhs) {
            delete[] _data;
            _length = rhs._length;
            _data = rhs._data;
            rhs._length = 0;
            rhs._data = nullptr;
        }
        return *this;
    }
    ~Vector() { delete[] _data; }

public:
    // Vector类接口.
    // 元素个数
    int size() const { return _length; }

    // 元素访问
    double& operator[](int idx) { return _data[idx]; }
    const double& operator[](int idx) const { return _data[idx]; }

    // 标量赋值：v = 3 使每个元素都变为3
    Vector& operator=(double value) {
        for (int i = 0; i < _length; ++i) {
            _data[i] = value;
        }
        return *this;
    }

    // 相等 / 不相等
    friend bool operator==(const Vector& lhs, const Vector& rhs) {
        if (lhs._length != rhs._length) {
            return false;
        }
        for (int i = 0; i < lhs._length; ++i) {
            if (lhs._data[i] != rhs._data[i]) {
                return false;
            }
        }
        return true;
    }
    friend bool operator!=(const Vector& lhs, const Vector& rhs) {
        return !(lhs == rhs);
    }

    // 向量 + 向量
    friend Vector operator+(const Vector& lhs, const Vector& rhs) {
        if (lhs._length != rhs._length) {
            return INVALID_VECTOR;
        }
        Vector result(lhs._length);
        for (int i = 0; i < lhs._length; ++i) {
            result._data[i] = lhs._data[i] + rhs._data[i];
        }
        return result;
    }
    // 向量 + 标量
    friend Vector operator+(const Vector& lhs, double value) {
        Vector result(lhs._length);
        for (int i = 0; i < lhs._length; ++i) {
            result._data[i] = lhs._data[i] + value;
        }
        return result;
    }
    friend Vector operator+(double value, const Vector& rhs) {
        return rhs + value;
    }

    // 向量 - 向量
    friend Vector operator-(const Vector& lhs, const Vector& rhs) {
        if (lhs._length != rhs._length) {
            return INVALID_VECTOR;
        }
        Vector result(lhs._length);
        for (int i = 0; i < lhs._length; ++i) {
            result._data[i] = lhs._data[i] - rhs._data[i];
        }
        return result;
    }
    // 向量 - 标量
    friend Vector operator-(const Vector& lhs, double value) {
        Vector result(lhs._length);
        for (int i = 0; i < lhs._length; ++i) {
            result._data[i] = lhs._data[i] - value;
        }
        return result;
    }
    // 取相反数
    friend Vector operator-(const Vector& rhs) {
        Vector result(rhs._length);
        for (int i = 0; i < rhs._length; ++i) {
            result._data[i] = -rhs._data[i];
        }
        return result;
    }

    // 向量 * 标量
    friend Vector operator*(const Vector& lhs, double value) {
        Vector result(lhs._length);
        for (int i = 0; i < lhs._length; ++i) {
            result._data[i] = lhs._data[i] * value;
        }
        return result;
    }
    friend Vector operator*(double value, const Vector& rhs) {
        return rhs * value;
    }

private:
    // Vector类私有实现方法
private:
    // 成员变量
    int _length;
    double* _data;

    // 定义流式输出
    friend std::ostream& operator<<(std::ostream& os, const Vector& vector);
};

std::ostream& operator<<(std::ostream& os, const Vector& vector) {
    //- 定义流式输出2
    os << "[";
    for (int i = 0; i < vector._length; ++i) {
        if (i > 0) {
            os << ", ";
        }
        os << vector._data[i];
    }
    os << "]";
    return os;
};

class Matrix
{
public:
    // 定义非法矩阵，这里用0 * 0矩阵表示，也可在Matrix中添加一个特殊标志位
    // 该矩阵用于在计算存在错误时，返回该矩阵，以代表存在错误
    static Matrix INVALID_MATRIX;

public:
    // Matrix类构造函数.
    Matrix() : _rows(0), _cols(0), _data(nullptr) { }
    Matrix(int row, int col) : _rows(row), _cols(col), _data(new double[row * col]()) { }
    Matrix(int row, int col, const double data[]) : _rows(row), _cols(col), _data(new double[row * col]) {
        memcpy(_data, data, row * col * sizeof(double));
    }
    Matrix(int row, int col, const double data) : _rows(row), _cols(col), _data(new double[row * col]) {
        for (int i = 0; i < row * col; ++i) {
            _data[i] = data;
        }
    }
    // 向量可转化为矩阵（1行n列）
    Matrix(const Vector& v) : _rows(1), _cols(v.size()), _data(new double[v.size()]) {
        for (int i = 0; i < _cols; ++i) {
            _data[i] = v[i];
        }
    }

    // 遵循五位一体原则
    Matrix(const Matrix& rhs) : _rows(rhs._rows), _cols(rhs._cols), _data(nullptr) {
        int total = _rows * _cols;
        if (total > 0) {
            _data = new double[total];
            memcpy(_data, rhs._data, total * sizeof(double));
        }
    }
    Matrix(Matrix&& rhs) noexcept : _rows(rhs._rows), _cols(rhs._cols), _data(rhs._data) {
        rhs._rows = 0;
        rhs._cols = 0;
        rhs._data = nullptr;
    }
    Matrix& operator=(const Matrix& rhs) {
        if (this != &rhs) {
            Matrix tmp(rhs);
            std::swap(_rows, tmp._rows);
            std::swap(_cols, tmp._cols);
            std::swap(_data, tmp._data);
        }
        return *this;
    }
    Matrix& operator=(Matrix&& rhs) noexcept {
        if (this != &rhs) {
            delete[] _data;
            _rows = rhs._rows;
            _cols = rhs._cols;
            _data = rhs._data;
            rhs._rows = 0;
            rhs._cols = 0;
            rhs._data = nullptr;
        }
        return *this;
    }
    ~Matrix() { delete[] _data; }

public:
    // Matrix类接口.
    int rows() const { return _rows; }
    int cols() const { return _cols; }

    // 行访问：m[r] 返回该行的首地址，从而支持 m[r][c]
    double* operator[](int r) { return _data + r * _cols; }
    const double* operator[](int r) const { return _data + r * _cols; }

    // 转置
    Matrix trans() const {
        Matrix result(_cols, _rows);
        for (int i = 0; i < _rows; ++i) {
            for (int j = 0; j < _cols; ++j) {
                result._data[j * result._cols + i] = _data[i * _cols + j];
            }
        }
        return result;
    }

    // 相等 / 不相等
    friend bool operator==(const Matrix& lhs, const Matrix& rhs) {
        if (lhs._rows != rhs._rows || lhs._cols != rhs._cols) {
            return false;
        }
        int total = lhs._rows * lhs._cols;
        for (int i = 0; i < total; ++i) {
            if (lhs._data[i] != rhs._data[i]) {
                return false;
            }
        }
        return true;
    }
    friend bool operator!=(const Matrix& lhs, const Matrix& rhs) {
        return !(lhs == rhs);
    }

    // 矩阵 + 矩阵（按元素相加）
    friend Matrix operator+(const Matrix& lhs, const Matrix& rhs) {
        if (lhs._rows != rhs._rows || lhs._cols != rhs._cols) {
            return INVALID_MATRIX;
        }
        Matrix result(lhs._rows, lhs._cols);
        int total = lhs._rows * lhs._cols;
        for (int i = 0; i < total; ++i) {
            result._data[i] = lhs._data[i] + rhs._data[i];
        }
        return result;
    }
    // 矩阵 - 矩阵（按元素相减）
    friend Matrix operator-(const Matrix& lhs, const Matrix& rhs) {
        if (lhs._rows != rhs._rows || lhs._cols != rhs._cols) {
            return INVALID_MATRIX;
        }
        Matrix result(lhs._rows, lhs._cols);
        int total = lhs._rows * lhs._cols;
        for (int i = 0; i < total; ++i) {
            result._data[i] = lhs._data[i] - rhs._data[i];
        }
        return result;
    }
    // 取相反数
    friend Matrix operator-(const Matrix& rhs) {
        Matrix result(rhs._rows, rhs._cols);
        int total = rhs._rows * rhs._cols;
        for (int i = 0; i < total; ++i) {
            result._data[i] = -rhs._data[i];
        }
        return result;
    }

    // 矩阵 * 标量
    friend Matrix operator*(const Matrix& lhs, double value) {
        Matrix result(lhs._rows, lhs._cols);
        int total = lhs._rows * lhs._cols;
        for (int i = 0; i < total; ++i) {
            result._data[i] = lhs._data[i] * value;
        }
        return result;
    }
    friend Matrix operator*(double value, const Matrix& rhs) {
        return rhs * value;
    }

    // 矩阵 * 矩阵
    friend Matrix operator*(const Matrix& lhs, const Matrix& rhs) {
        if (lhs._cols != rhs._rows) {
            return INVALID_MATRIX;
        }
        Matrix result(lhs._rows, rhs._cols);
        for (int i = 0; i < lhs._rows; ++i) {
            for (int j = 0; j < rhs._cols; ++j) {
                double sum = 0;
                for (int k = 0; k < lhs._cols; ++k) {
                    sum += lhs._data[i * lhs._cols + k] * rhs._data[k * rhs._cols + j];
                }
                result._data[i * result._cols + j] = sum;
            }
        }
        return result;
    }

private:
    // Matrix类私有实现方法
private:
    // 成员变量
    int _rows;
    int _cols;
    double* _data;

    // 定义流式输出
    friend std::ostream& operator<<(std::ostream& out, const Matrix& rhs);
}; // class Matrix类定义结束.

Vector Vector::INVALID_VECTOR;
Matrix Matrix::INVALID_MATRIX;

#if 1
// 提供的测试代码
// 该测试用例中涉及的Vector及Matrix自行设计，逐渐熟悉并掌握类接口设计能力
// 建议可以先注释掉全部或大部分测试代码，从而以免在一开始因代码仅完成很少部分，产生太多编译错误
// 仅通过测试代码分析类的职责，开发完成后，放开测试代码
// 测试不通过，在考虑职责分析是否有误解
// 建议思考的方式为“我应该为Vector和Matrix提供什么接口，这些接口应当完成什么功能以满足他们的职责”为出发点，实现后通过测试用例验证
// 而非“我应该为Vector和Matrix提供什么接口，以能通过测试代码”为出发点，通不过一句，改一个函数，通过一句，就转移到下一个函数的方式
// 前者以对象为中心，考虑职责，在思考过程和实现过程中，类独立设计并实现，最终通过交互完成功能，类设计和实现的过程和测试代码的顺序无关，
// 仅与自身从测试代码中分析并融合出的职责需求有关
// 后者以过程为中心，考虑功能，思考过程和实现的过程中，类在不断的“测试过程”中运行，以测试代码运行的顺序增加功能

int main(int argc, char* argv[])
{
    // 通过传递元素素组初始化向量，最终将得到3个元素
    double data1[] = { 3.4, 4.4, 6.0 };
    Vector v(sizeof(data1) / sizeof(double), data1);

    // 确保完备的初始化向量
    assert(v.size() == sizeof(data1) / sizeof(double));
    for (int idx = 0; idx < sizeof(data1) / sizeof(double); ++idx) {
        assert(v[idx] == data1[idx]);
    }

    // v的值应等于自身，且不会不等于自身
    assert(v == v);
    assert(!(v != v));

    // v + v按元素分别求和的结果，相当于每个元素直接与2相乘
    assert(v + v == v * 2);

    // v - v按元素分别求和的结果，相当于v加上v的相反数
    assert(v - v == v + (-v));

    // v = 3的结果使向量的每个元素都变为3，因此等于直接初始化一个只有三个元素，且初始值为3的向量
    assert((v = 3) == Vector(sizeof(data1) / sizeof(double), 3));

    // v + 3的结果使向量的每个元素都加上3，因此等于直接初始化一个只有三个元素，且初始值为6的向量
    // 而 v - 3则直接初始化一个只有三个元素，且初始值为0的向量
    assert(v + 3 == Vector(sizeof(data1) / sizeof(double), 6));
    assert(v - 3 == Vector(sizeof(data1) / sizeof(double), 0.0));

    // 另行定义一个有十个元素，且每个元素值为5的向量
    Vector v2(10, 5);

    // 确保其正确初始化
    assert(v2.size() == 10);
    for (int idx = 0; idx < v2.size(); ++idx) {
        assert(v2[idx] == 5);
    }

    // 两个元素个数不相等的向量相加，其结果为【无效向量】
    assert(v + v2 == Vector::INVALID_VECTOR);

    //////////////////////////////////////////////////
    // 通过传递元素素组初始化矩阵，3( 行) X 2(列) 矩阵为：
    // 1 1
    // 1 1
    // 1 1
    double data2[] = { 1, 1, 1, 1, 1, 1 };
    Matrix m1(3, 2, data2);

    // m4等于m1乘以标量2，因此按元素分别求乘积，得到3( 行) X 2(列) 矩阵，为：
    // 2 2
    // 2 2
    // 2 2
    Matrix m4 = m1 * 2;

    // 确保m1初始化正确，且与标量乘积正确
    assert(m4.rows() == 3);
    assert(m4.cols() == 2);
    for (int r = 0; r < 2; ++r) {
        for (int c = 0; c < 2; ++c) {
            assert(m4[r][c] == 2);
        }
    }

    // 以同样的数组初始化矩阵，但如果行数、列数不同，获得的矩阵也不同
    Matrix m2(6, 1, data2);
    Matrix m3(3, 2, data2);

    // 因此m1与m2同样有6个1，但行列不同，因此不相等
    assert(m1 != m2);
    // 只有m3这样的行列相同，元素相同，才应相等
    assert(m1 == m3);

    // 同样的结果可以通过直接初始化每个元素为一个相同的数值得到
    assert(m1 == Matrix(3, 2, 1));

    // m1相加之后，应得到一个3行2列，元素全为2的矩阵
    assert(m1 + m1 == Matrix(3, 2, 2));
    // 但如果矩阵行列不同，无法直接相加，只能得到非法矩阵
    assert(m1 + m2 == Matrix::INVALID_MATRIX);

    // 同样，减法按元素相减，相当于加上相反数
    assert(m1 - m1 == m1 + (-m1));
    // 相反数的结果应正确
    assert(-m1 == Matrix(3, 2, -1));

    // 在乘法中，如果矩阵行列不满足条件，只能得到非法矩阵
    assert(m1 * m1 == Matrix::INVALID_MATRIX);
    // 满足乘法条件，m1与其转置矩阵的乘积((3 X 2) X (2 X 3))为3行3列元素为2矩阵
    assert(m1 * m1.trans() == Matrix(3, 3, 2));
    // 满足乘法条件，m1转置矩阵与m1的乘积((2 X 3) X (3 X 2))为2行2列元素为3矩阵
    assert(m1.trans() * m1 == Matrix(2, 2, 3));

    // 向量可转化为矩阵与矩阵相乘，同样要满足矩阵乘法条件，由于v相当于1X3矩阵，元素为3，因此结果为1X2矩阵，元素为9
    assert(Matrix(v) * m1 == Matrix(1, 2, 9));
    // 改变顺序后也可通过转置获得另一个乘积，因此结果为2X1矩阵，元素为9，即相当于上面一个结果的转置
    assert(m1.trans() * Matrix(v).trans() == Matrix(2, 1, 9));

    // 资源管理
    Matrix m5 = m4;
    assert(m5 == m4);

    Matrix m6 = std::move(m4);
    assert(m6 != m4);

    m6 = m5;
    assert(m6 == m5);

    m6 = std::move(m5);
    assert(m6 != m5);
    return 0;
}

#endif
