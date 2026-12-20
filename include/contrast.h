#pragma once
#include <vector>

std::vector<int>contrast(
   const std::vector<int>& grays//const是为了读取而不会意外修改数据
   //& grays这样的话可以访问原始的列表，&这里表示声明引用
);