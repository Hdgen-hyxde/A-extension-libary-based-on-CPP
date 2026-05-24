/*
 * 此头文件包含了一些cpp中没有，且比较复杂的数学操作函数
 */
#pragma once

#include <vector>

namespace hmp {
    enum class Error_Code;
    using Result = Error_Code;
    class Fraction;
    class Expectation;
    Result Matrix_Calculate(std::vector<std::vector<Fraction>>& Matrix, std::vector<int>* result_ptr);
    Result Matrix_Calculate(std::vector<std::vector<int>>const&Matrix,std::vector<int>* result_ptr);
}