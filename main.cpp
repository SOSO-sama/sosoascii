
#include <iostream>  // 标准输入与输出
#include <string>    // 字符串类型
#include <vector>    // 动态数组

// 启用 stb_image 库的具体实现
#define STB_IMAGE_IMPLEMENTATION
#include "include/stb_image.h"

int main() {

    // ==============================
    // 1. 读取用户输入
    // ==============================

    std::string path;

    std::cout << "Enter image path: ";
    std::getline(std::cin, path);

    // 用于接收原始图片的信息
    int width;
    int height;
    int channels;

    // 初始化整张图片的平均灰度极值
    int min_gray = 255;
    int max_gray = 0;

    // 保存所有区域的平均灰度
    // 定义在循环外部，避免每次循环重新创建
    std::vector<int> grays;


    // ==============================
    // 2. 读取图片
    // ==============================

    // 强制将图片解码为 RGB 三通道格式
    // channels 保存的是原始图片的通道数量
    unsigned char* image = stbi_load(
        path.c_str(),
        &width,
        &height,
        &channels,
        3
    );

    // 判断图片是否读取成功
    if (image == nullptr) {
        std::cout << "Failed to load image\n";
        return 1;
    }

    // 输出原始图片信息
    std::cout << "Width: " << width << "\n";
    std::cout << "Height: " << height << "\n";
    std::cout << "Channels: " << channels << "\n";


    // ==============================
    // 3. 设置字符画尺寸
    // ==============================

    // ASCII 字符按照预设密度从高到低排列
    std::string chars = "@%#*+=-:. ";

    // 设置目标字符画宽度
    int target_width ;
    std::cout<<"input the target_width:";
    std::cin>>target_width;
    if(std::cin.fail()){//会返回一个bool来检测数据流失败还是成功，它是判断数据是否输入失败
        //如果是数字则成功，所以是false
        std::cout<<"invalid input. \n";
        stbi_image_free(image);
        return 1;
    }
    if (target_width<=0){
        std::cout<<"Error: Target width must be greater than 0.\n";
        stbi_image_free(image);
        return 1;
    }


    // 防止目标宽度超过原始图片宽度
    if (width < target_width) {
        std::cout << "Image width must be at least "
                  << target_width << " pixels.\n";

        stbi_image_free(image);
        return 1;
    }

    // 终端字符宽度与高度的近似比值
    double aspect_ratio = 0.5;

    // 根据原始图片比例计算目标字符画高度
    // 转换为 double，避免整数除法丢失小数
    int target_height =
        (double)height / width * target_width * aspect_ratio;

    // 保证目标高度至少为 1
    if (target_height < 1) {
        target_height = 1;
    }


    // ==============================
    // 4. 区域平均采样算法
    // ==============================

    // 第一层循环：遍历字符画的纵坐标
    for (int y = 0; y < target_height; y++) {

        // 第二层循环：遍历字符画的横坐标
        for (int x = 0; x < target_width; x++) {

            // 计算当前区域在原始图片中的横向边界
            // 使用 long long 降低整数乘法溢出的风险
            int start_x =
                (long long)x * width / target_width;

            int end_x =
                (long long)(x + 1) * width / target_width;

            // 计算当前区域在原始图片中的纵向边界
            int start_y =
                (long long)y * height / target_height;

            int end_y =
                (long long)(y + 1) * height / target_height;

            // 当前区域的灰度累加器
            // 每处理一个新的区域，重新初始化为 0
            long long sum = 0;

            // 第三层循环：遍历区域内部的纵坐标
            for (int sy = start_y; sy < end_y; sy++) {

                // 第四层循环：遍历区域内部的横坐标
                for (int sx = start_x; sx < end_x; sx++) {

                    // 将二维像素坐标转换为一维 RGB 索引
                    // 每个像素包含 R、G、B 三个数值
                    long long index =
                        ((long long)sy * width + sx) * 3;

                    // 读取当前像素的 RGB 数据
                    int r = image[index];
                    int g = image[index + 1];
                    int b = image[index + 2];

                    // 使用加权公式将 RGB 转换为灰度
                    int gray = 0.299 * r
                             + 0.587 * g
                             + 0.114 * b;

                    // 累加当前区域内的灰度值
                    sum = sum + gray;
                }
            }

            // 计算当前区域包含的像素数量
            long long count =
                (long long)(end_y - start_y)
                * (end_x - start_x);

            // 计算当前区域的平均灰度
            int average = sum / count;

            // 将平均灰度复制到动态数组末尾
            // 相当于 Python 的 grays.append(average)
            grays.push_back(average);
        }
    }

    // 四层循环全部结束
    // grays 中已经按照从左到右、从上到下的顺序
    // 保存了所有区域的平均灰度


    // ==============================
    // 5. 寻找最大灰度与最小灰度
    // ==============================

    // 范围 for 循环
    // 相当于 Python 的 for gray in grays:
    for (int gray : grays) {

        // 如果当前灰度更小，则更新最小值
        if (gray < min_gray) {
            min_gray = gray;
        }

        // 如果当前灰度更大，则更新最大值
        // 使用两个独立的 if，分别判断最大值和最小值
        if (gray > max_gray) {
            max_gray = gray;
        }
    }


    // ==============================
    // 6. 输出统计信息
    // ==============================

    std::cout << "Target width: " << target_width << "\n";
    std::cout << "Target height: " << target_height << "\n";

    // size() 相当于 Python 的 len()
    std::cout << "Total regions: " << grays.size() << "\n";

    std::cout << "Min gray: " << min_gray << "\n";
    std::cout << "Max gray: " << max_gray << "\n";


    // ==============================
    // 7. 对比度拉伸
    // ==============================

    // 设置目标灰度范围
    int target_min_gray = 0;
    int target_max_gray = 255;

    // 创建动态数组，保存拉伸后的灰度
    std::vector<int> scaled_grays;

    // 遍历原始平均灰度数组
    for (int gray : grays) {

        // 如果最大灰度等于最小灰度，
        // 说明所有采样区域的平均灰度相同
        if (min_gray == max_gray) {

            // 保留原始灰度，防止除以零
            int scaled_gray = gray;

            // 保存灰度
            scaled_grays.push_back(scaled_gray);
        }

        else {

            // 线性对比度拉伸
            // 将原始灰度范围映射到目标灰度范围
            // 原理类似 Max/MSP 中的 scale 对象
            //
            // 先进行乘法，再进行除法，
            // 避免整数除法提前丢失精度

            int scaled_gray =
                (gray - min_gray)
                * (target_max_gray - target_min_gray)
                / (max_gray - min_gray)
                + target_min_gray;

            // 保存拉伸后的灰度
            scaled_grays.push_back(scaled_gray);
        }
    }


    // ==============================
    // 8. ASCII 字符映射
    // ==============================

    // 记录已经输出的字符数量
    // 定义在循环外部，保证计数能够持续累加
    long long char_count = 0;

    // 在统计信息和字符画之间添加空行
    std::cout << "\n";

    // 遍历对比度拉伸后的灰度数组
    for (int scaled_gray : scaled_grays) {

        // 将灰度范围 0～255 映射到字符索引 0～9
        int char_index = scaled_gray * 9 / 255;

        // 根据索引读取对应的 ASCII 字符
        char pixel = chars[char_index];

        // 输出当前字符
        std::cout << pixel;

        // 更新已经输出的字符数量
        char_count++;

        // 当字符数量是目标宽度的整数倍时换行
        // % 是取余运算符
        if (char_count % target_width == 0) {
            std::cout << "\n";
        }
    }


    // ==============================
    // 9. 释放内存
    // ==============================

    // 释放 stb_image 分配的图片内存
    stbi_image_free(image);

    // grays 和 scaled_grays 是局部 vector 对象
    // main 函数结束时会自动释放其占用的内存

    return 0;
}
