#include <iostream>  // 标准输入与输出
#include <string>    // 字符串类型
#include <vector>    // 动态数组
#include <fstream>   // 文件输入与输出
#include <limits>    // 获取数值类型的范围信息
#include <cstdio>    // 文件删除操作 remove()

// 启用 stb_image 库的具体实现
#define STB_IMAGE_IMPLEMENTATION
#include "include/stb_image.h"

int main() {

    // ==============================
    // 1. 读取用户输入
    // ==============================

    // 保存用户输入的图片路径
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
    // image 保存解码后图片数据的起始内存地址
    unsigned char* image = stbi_load(
        path.c_str(),
        &width,
        &height,
        &channels,
        3
    );

    // 判断图片是否读取成功
    // nullptr 表示没有获得有效的图片内存地址
    if (image == nullptr) {
        std::cout << "Failed to load image.\n";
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

    // 定义目标字符画宽度
    int target_width;

    // 接收用户输入的目标宽度
    std::cout << "Enter target width: ";
    std::cin >> target_width;

    // 检测输入流是否处于失败状态
    // fail() 返回 bool 类型
    // true：输入流处于失败状态
    // false：输入流没有处于失败状态
    if (std::cin.fail()) {
        std::cout << "Invalid input.\n";

        // 释放之前分配的图片内存
        stbi_image_free(image);

        // 异常结束程序
        return 1;
    }

    // 防止目标宽度小于或等于 0
    if (target_width <= 0) {
        std::cout
            << "Error: Target width must be greater than 0.\n";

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
    // 转换为 double，避免整数除法提前丢失小数
    int target_height =
        (double)height / width
        * target_width
        * aspect_ratio;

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
    // 8. 创建并打开输出文件
    // ==============================

    // 定义字符串，保存用户指定的文件路径
    std::string output_path;

    // 清理 std::cin >> target_width 之后
    // 输入流中残留的字符
    //
    // numeric_limits<streamsize>::max()
    // 表示 streamsize 类型能够表示的最大值
    //
    // ignore() 丢弃当前输入行剩余的字符，
    // 直到遇到换行符，并将换行符一起丢弃
    std::cin.ignore(
        std::numeric_limits<std::streamsize>::max(),
        '\n'
    );

    // 提示用户输入文件保存路径
    std::cout << "Enter save path: ";

    // 读取完整的一行字符串
    // 支持包含空格的文件路径
    std::getline(std::cin, output_path);

    // 根据用户指定的路径创建文件输出流
    //
    // std::ofstream 是标准库提供的文件输出流类型
    // file 是我们自己命名的文件输出流对象
    //
    // 如果文件不存在，则尝试创建文件
    // 如果文件已经存在，默认清空原有内容
    std::ofstream file(output_path);

    // 检测文件是否打开失败
    if (file.fail()) {

        std::cout << "Failed to open output file.\n";

        // 释放图片内存
        stbi_image_free(image);

        // 异常结束程序
        return 1;
    }


    // ==============================
    // 9. ASCII 字符映射与文件写入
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

        // 将当前字符输出到终端
        std::cout << pixel;

        // 将当前字符写入用户指定的输出文件
        file << pixel;

        // 更新已经输出的字符数量
        char_count++;

        // 当字符数量是目标宽度的整数倍时换行
        // % 是取余运算符
        if (char_count % target_width == 0) {

            // 终端换行
            std::cout << "\n";

            // 文件换行
            file << "\n";
        }
    }


    // ==============================
    // 10. 关闭文件与检测写入状态
    // ==============================

    // 尝试将缓冲区中剩余的数据写出，
    // 然后关闭文件输出流
    file.close();

    // 检测文件写入或关闭过程中是否发生错误
    //
    // 即使文件已经关闭，file 对象仍然存在，
    // 因此仍然可以调用 fail() 成员函数
    if (file.fail()) {

        std::cout << "Failed to write output file.\n";

        // 释放图片内存
        stbi_image_free(image);

        // 异常结束程序
        return 1;
    }


    // ==============================
    // 11. 询问用户是否保留文件
    // ==============================

    // 定义字符串，保存用户的选择
    std::string select;

    // 提示用户是否保留已经生成的文件
    std::cout << "\nDo you want to keep this file?\n";
    std::cout << "yes or no: ";

    // 读取用户输入的完整字符串
    std::getline(std::cin, select);

    // 如果用户选择 no，则删除文件
    if (select == "no") {

        // std::remove() 是 <cstdio> 提供的函数
        // 用于删除指定路径的文件
        //
        // output_path 是 std::string 类型
        // c_str() 返回 C 风格字符串的指针
        //
        // remove() 返回 int 类型
        // 0：删除成功
        // 非 0：删除失败
        int result = std::remove(output_path.c_str());

        // 判断文件是否删除成功
        if (result == 0) {

            std::cout << "File deleted successfully.\n";
        }

        else {

            std::cout << "Failed to delete file.\n";

            // 释放图片内存
            stbi_image_free(image);

            // 异常结束程序
            return 1;
        }
    }

    // 如果用户选择 yes，则保留文件
    else if (select == "yes") {

        std::cout << "File saved successfully.\n";

        // 输出文件保存路径
        std::cout << "Save path: " << output_path << "\n";
    }

    // 如果用户输入其他内容，则默认保留文件
    // 防止用户因为输入错误而意外删除文件
    else {

        std::cout << "Invalid selection. File kept.\n";
    }


    // ==============================
    // 12. 释放内存与结束程序
    // ==============================

    // 无论用户选择保留文件还是删除文件，
    // 正常结束程序前都需要释放图片内存
    stbi_image_free(image);

    // grays 和 scaled_grays 是局部 vector 对象
    // path、output_path 和 select 是局部 string 对象
    //
    // main 函数结束时，这些对象会自动销毁，
    // 并释放它们管理的内存资源

    // 正常结束程序
    return 0;
}