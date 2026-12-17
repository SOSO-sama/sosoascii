#include "include/grayscale.h"//主要目的是让编译器能够检查函数接口与实现的一致性。

int rgb_to_gray(int r, int g, int b) {
    int gray = 0.299 * r + 0.587 * g + 0.114 * b;
    return gray;
}