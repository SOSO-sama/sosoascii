#include <iostream>  // 标准输入与输出
#include <string>    // 字符串类型
#include <vector>    // 动态数组
#include <fstream>   // 文件输入与输出
#include <limits>    // 数值类型的范围信息
#include <filesystem>//检测文件是否存在，获取文件大小，创建目录


// 启用 stb_image 库的具体实现
#define STB_IMAGE_IMPLEMENTATION
#include "include/stb_image.h"

int main() {

    // ==============================
    // 1. 读取用户输入
    // ==============================

    // 保存原始图片路径
    std::string path;

    std::cout << "Enter image path: ";
    std::getline(std::cin, path);

    // 保存原始图片信息
    int width;
    int height;
    int channels;

    // 初始化灰度极值
    int min_gray = 255;
    int max_gray = 0;

    // 保存所有区域的平均灰度
    std::vector<int> grays;

    // 保存完整的 ASCII 字符画
    // 字符画先存储在内存中，而不是直接写入文件
    std::string ascii_art;


    // ==============================
    // 2. 读取图片
    // ==============================

    // 强制将图片解码为 RGB 三通道格式
    // image 保存图片数据的起始内存地址
    unsigned char* image = stbi_load(
        path.c_str(),
        &width,
        &height,
        &channels,
        3
    );

    // 检测图片是否读取成功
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

    // 保存用户指定的字符画宽度
    int target_width;

    std::cout << "Enter target width: ";
    std::cin >> target_width;

    // 检测用户输入是否失败
    if (std::cin.fail()) {

        std::cout << "Invalid input.\n";

        stbi_image_free(image);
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

    // 终端字符宽高比例补偿
    double aspect_ratio = 0.5;

    // 根据原始图片比例计算目标高度
    // 转换为 double，防止整数除法丢失小数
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

    // 第一层循环：遍历字符画纵坐标
    for (int y = 0; y < target_height; y++) {

        // 第二层循环：遍历字符画横坐标
        for (int x = 0; x < target_width; x++) {

            // 计算原始图片中的横向区域边界
            int start_x =
                (long long)x * width / target_width;

            int end_x =
                (long long)(x + 1) * width / target_width;

            // 计算原始图片中的纵向区域边界
            int start_y =
                (long long)y * height / target_height;

            int end_y =
                (long long)(y + 1) * height / target_height;

            // 当前区域的灰度累加器
            // 每处理一个新区域，重新初始化为 0
            long long sum = 0;

            // 第三层循环：遍历区域内部纵坐标
            for (int sy = start_y; sy < end_y; sy++) {

                // 第四层循环：遍历区域内部横坐标
                for (int sx = start_x; sx < end_x; sx++) {

                    // 将二维坐标转换为一维 RGB 索引
                    long long index =
                        ((long long)sy * width + sx) * 3;

                    // 读取当前像素的 RGB 数据
                    int r = image[index];
                    int g = image[index + 1];
                    int b = image[index + 2];

                    // RGB 加权灰度转换
                    int gray =
                        0.299 * r
                        + 0.587 * g
                        + 0.114 * b;

                    // 累加当前区域的灰度
                    sum = sum + gray;
                }
            }

            // 计算当前区域包含的像素数量
            long long count =
                (long long)(end_y - start_y)
                * (end_x - start_x);

            // 计算当前区域的平均灰度
            int average = sum / count;

            // 将平均灰度追加到动态数组
            grays.push_back(average);
        }
    }


    // ==============================
    // 5. 寻找最大灰度与最小灰度
    // ==============================

    // 遍历所有区域的平均灰度
    for (int gray : grays) {

        // 更新最小灰度
        if (gray < min_gray) {
            min_gray = gray;
        }

        // 更新最大灰度
        if (gray > max_gray) {
            max_gray = gray;
        }
    }


    // ==============================
    // 6. 输出统计信息
    // ==============================

    std::cout << "Target width: " << target_width << "\n";
    std::cout << "Target height: " << target_height << "\n";
    std::cout << "Total regions: " << grays.size() << "\n";
    std::cout << "Min gray: " << min_gray << "\n";
    std::cout << "Max gray: " << max_gray << "\n";


    // ==============================
    // 7. 对比度拉伸
    // ==============================

    // 设置目标灰度范围
    int target_min_gray = 0;
    int target_max_gray = 255;

    // 保存对比度拉伸后的灰度
    std::vector<int> scaled_grays;

    for (int gray : grays) {

        // 如果最大灰度等于最小灰度，
        // 保留原始灰度，避免除以零
        if (min_gray == max_gray) {

            int scaled_gray = gray;

            scaled_grays.push_back(scaled_gray);
        }

        else {

            // 线性对比度拉伸
            // 原理类似 Max/MSP 中的 scale 对象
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
    // 8. ASCII 字符映射与内存存储
    // ==============================

    // 记录已经生成的字符数量
    long long char_count = 0;

    // 在统计信息与字符画之间添加空行
    std::cout << "\n";

    // 遍历对比度拉伸后的灰度
    for (int scaled_gray : scaled_grays) {

        // 将灰度范围 0～255 映射到字符索引 0～9
        int char_index = scaled_gray * 9 / 255;

        // 根据索引读取对应的 ASCII 字符
        char pixel = chars[char_index];

        // 将当前字符输出到终端
        std::cout << pixel;

        // 将当前字符追加到字符串
        // 此时只修改内存，不创建磁盘文件
        ascii_art.push_back(pixel);

        // 更新字符数量
        char_count++;

        // 判断当前行是否已经输出完成
        if (char_count % target_width == 0) {

            // 终端换行
            std::cout << "\n";

            // 在字符串中追加换行符
            ascii_art.push_back('\n');
        }
    }

    // 循环结束后：
    // ascii_art 已经保存完整的字符画，
    // 包括所有 ASCII 字符和换行符。


    // ==============================
    // 9. 释放原始图片内存
    // ==============================

    // 图像处理已经全部完成，
    // 后续保存文件不再需要原始 RGB 数据
    stbi_image_free(image);

    // 将指针设置为空，避免误用已经释放的内存
    image = nullptr;


    // ==============================
    // 10. 询问用户是否保存文件
    // ==============================

    // 清理之前使用 cin >> target_width
    // 后残留在输入流中的字符和换行符
    std::cin.ignore(
        std::numeric_limits<std::streamsize>::max(),
        '\n'
    );

    // 保存用户的选择
    std::string select;

    std::cout << "\nDo you want to save this file?\n";
    std::cout << "yes or no: ";

    std::getline(std::cin, select);

    // 如果用户选择不保存
    if (select == "no") {

        std::cout << "File not saved.\n";

        // 直接结束程序
        // 因为没有创建文件，所以不需要删除文件
        return 0;
    }

    // 如果用户输入的既不是 yes，也不是 no
    if (select != "yes") {

        std::cout << "Invalid selection. File not saved.\n";

        return 1;
    }


    // ==============================
    // 11. 读取文件保存路径
    // ==============================

    // 只有用户输入 yes，程序才会执行到这里

    std::string output_path;

    std::cout << "Enter save path: ";

    // 读取完整路径，支持包含空格的文件名
    std::getline(std::cin, output_path);
    
    // 检测用户是否输入了空路径
    // empty() 返回 bool 类型
    // true：字符串为空
    // false：字符串不为空
    if (output_path.empty()) {

        std::cout << "Error: Save path cannot be empty.\n";

        return 1;
    }
    


    // 防止用户直接输入与原始图片相同的路径
    // 注意：这里只能检测两个路径字符串是否完全相同
    if (output_path == path) {

        std::cout << "Error: Cannot overwrite the source image.\n";

        return 1;
    }

    bool file_exists = std::filesystem::exists(output_path);
    if (file_exists == true){
        std::cout<< "Error: file already exists.\n";
        return 1;
    }

    // ==============================
    // 12. 创建并打开输出文件
    // ==============================

    // 用户已经确认保存，并输入了文件路径
    // 此时才真正创建文件输出流
    //
    // 注意：ofstream 默认会覆盖已经存在的同名文件
    std::ofstream file(output_path);

    // 检测文件是否打开失败
    if (file.fail()) {

        std::cout << "Failed to open output file.\n";

        return 1;
    }


    // ==============================
    // 13. 将完整字符画写入文件
    // ==============================

    // ascii_art 已经包含完整的字符画
    // 因此不需要再次使用循环逐个写入字符
    file << ascii_art;

    // 关闭文件输出流
    // 尝试将缓冲区剩余的数据写入文件
    file.close();

    // 检测文件写入或关闭是否失败
    if (file.fail()) {

        std::cout << "Failed to write output file.\n";

        return 1;
    }

    // 输出保存成功的信息
    std::cout << "File saved successfully.\n";
    std::cout << "Save path: " << output_path << "\n";


    // ==============================
    // 14. 正常结束程序
    // ==============================

    // 原始图片内存已经在第九部分释放
    //
    // vector、string 和 ofstream 都是局部对象，
    // main 函数结束时会自动销毁

    return 0;
}