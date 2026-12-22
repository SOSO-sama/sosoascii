
// C++ 标准库
#include <iostream>      // 标准输入与输出
#include <string>        // 字符串类型
#include <vector>        // 动态数组
#include <fstream>       // 文件输入与输出
#include <limits>        // 数值类型的范围信息
#include <filesystem>    // 文件系统操作（C++17）

// 第三方图片解码库
// STB_IMAGE_IMPLEMENTATION 只能在一个源文件中定义
#define STB_IMAGE_IMPLEMENTATION
#include "include/stb_image.h"

// 项目自定义模块
#include "include/sampling.h"
#include "include/contrast.h"
#include "include/ascii.h"
#include "include/file.h"


// ============================================================
// 主函数：程序入口
// ============================================================

int main() {

    // ========================================================
    // 1. 读取用户输入与初始化变量
    // ========================================================

    // 保存原始图片的文件路径
    std::string source_path;
    std::string output_path;
    std::cout << "Enter image path: ";

    std::getline(std::cin, source_path);

    // 保存原始图片的尺寸和通道信息
    int width;
    int height;
    int channels;

    // 保存最终生成的完整 ASCII 字符画
    // 先将字符画存储在内存中，
    // 等待用户确认后再写入磁盘


    // ========================================================
    // 2. 图片读取与解码
    // ========================================================


    unsigned char* image = stbi_load(
        source_path.c_str(),
        &width,
        &height,
        &channels,
        3
    );

    // 检查图片是否成功加载
    if (image == nullptr) {
        std::cout << "Failed to load image.\n";
        return 1;
    }

    // 输出原始图片信息
    std::cout << "Width: " << width << "\n";
    std::cout << "Height: " << height << "\n";
    std::cout << "Channels: " << channels << "\n";


    // ========================================================
    // 3. 设置字符画尺寸
    // ========================================================

    // 保存用户指定的字符画宽度
    int target_width;

    std::cout << "Enter target width: ";
    std::cin >> target_width;

    // --------------------------------------------------------
    // 3.1 检查输入是否合法
    // --------------------------------------------------------

    // 如果用户输入无法转换为整数，
    // cin 将进入失败状态
    if (std::cin.fail()) {

        std::cout << "Invalid input.\n";

        // 提前结束程序之前释放图片内存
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

    // 当前采样算法只允许缩小图片或保持原始宽度
    // 防止目标宽度超过原始图片宽度
    if (width < target_width) {

        std::cout << "Image width must be at least "
                  << target_width << " pixels.\n";

        stbi_image_free(image);

        return 1;
    }

    // --------------------------------------------------------
    // 3.2 计算目标字符画高度
    // --------------------------------------------------------

 
    double aspect_ratio = 0.5;


    int target_height =
        (double)height / width
        * target_width
        * aspect_ratio;

    // 防止极宽图片计算出 0 行字符
    // 保证目标高度至少为 1
    if (target_height < 1) {
        target_height = 1;
    }

    std::vector<int> grays = average_sampling(
    image,
    width,
    height,
    target_width,
    target_height
    );

    // ========================================================
    // 6. 输出图片处理统计信息
    // ========================================================

    std::cout << "Target width: " << target_width << "\n";
    std::cout << "Target height: " << target_height << "\n";
 


    // ========================================================
    // 7. 线性对比度拉伸
    // ========================================================


    std::vector<int>scaled_grays=contrast(
        grays
    );


    // ========================================================
    // 8. ASCII 字符映射与内存存储
    // ========================================================


    std::string ascii_art = ascii_mapping(
        scaled_grays,
        target_width
    );
    std::cout << "\n";
    std::cout << ascii_art;

    stbi_image_free(image);

    // 将指针设置为空，
    // 避免后续误用已经释放的内存地址
    image = nullptr;


    /*
     * 前面使用了：
     *
     * std::cin >> target_width;
     *
     * 输入整数后，换行符可能仍然留在输入流中。
     *
     * 如果直接使用 getline()，
     * 就可能读取到残留的换行符。
     *
     * 因此先使用 cin.ignore() 清理输入流。
     */

    std::cin.ignore(
        std::numeric_limits<std::streamsize>::max(),
        '\n'//不限制丢弃字符的数量，一直丢弃，直到遇到换行符或者输入结束。
    );

    // 保存用户的选择
    std::string select;

    std::cout << "\nDo you want to save this file?\n";
    std::cout << "yes or no: ";

    std::getline(std::cin,select);

    if (select == "no") {
    std::cout << "File not saved.\n";
    return 0;
}

    if (select != "yes") {
        std::cout << "Invalid selection.\n";
        return 1;
    }
 
    std::cout << "Enter save path: ";
    std::getline(std::cin, output_path);

    bool save_succes = save_ascii(ascii_art,
        output_path,
        source_path
    );
    if (save_succes == false){
        return 1;//保存失败，记得判断函数返回值
    }
    // 输出保存成功的信息
    std::cout << "File saved successfully.\n";
    std::cout << "Save path: " << output_path << "\n";


    // ========================================================
    // 14. 正常结束程序
    // ========================================================
    return 0;
}
