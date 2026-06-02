/*
 * 此头文件包含了我个人常用的有关输入的文件声明
 */
#pragma once
#include <iostream>

namespace input {
    template<typename T> T SafeNumberInput(const std::string&str);
    char SafeCharInput(const std::string&str);
    int ChooseInput(std::string const&str,int ChooseRange);
    int ChooseInput(std::string const&str,int MinRange,int MaxRange);
}