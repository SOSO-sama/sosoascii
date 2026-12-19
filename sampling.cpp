#include "include/sampling.h"
#include "include/grayscale.h"

std::vector<int> average_sampling(
    unsigned char* image,
    int width,
    int height,
    int target_width,
    int target_height
){
    std::vector<int>grays;
        for (int y = 0; y < target_height; y++) {

        // 第二层循环：遍历字符画横坐标
        for (int x = 0; x < target_width; x++) {
            // 横向起始坐标（包含）
            int start_x =
                (long long)x * width / target_width;
            // 横向结束坐标（不包含）
            int end_x =
                (long long)(x + 1) * width / target_width;
            // 纵向起始坐标（包含）
            int start_y =
                (long long)y * height / target_height;
            // 纵向结束坐标（不包含）
            int end_y =
                (long long)(y + 1) * height / target_height;

            long long sum = 0;


            for (int sy = start_y; sy < end_y; sy++) {

                for (int sx = start_x; sx < end_x; sx++) {


                    long long index =
                        ((long long)sy * width + sx) * 3;

                    int r = image[index];
                    int g = image[index + 1];
                    int b = image[index + 2];

                    int gray = rgb_to_gray(r, g, b);

                    // 将当前像素的灰度累加到区域总灰度
                    sum = sum + gray;
                }
            }


            // ------------------------------------------------
            // 4.5 计算区域平均灰度
            // ------------------------------------------------

            // 当前矩形区域包含的像素数量
            //
            // count = 区域高度 × 区域宽度
            long long count =
                (long long)(end_y - start_y)
                * (end_x - start_x);

            // 平均灰度 = 灰度总和 / 像素数量
            // 整数除法会舍弃小数部分
            int average = sum / count;

            // 将当前区域的平均灰度追加到动态数组
            grays.push_back(average);
        }
    }
    return grays;
}