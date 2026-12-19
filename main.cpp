
// ============================================================
// 0. 头文件与第三方库
// ============================================================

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


// ============================================================
// 主函数：程序入口
// ============================================================

int main() {

    // ========================================================
    // 1. 读取用户输入与初始化变量
    // ========================================================

    // 保存原始图片的文件路径
    std::string path;

    std::cout << "Enter image path: ";
    std::getline(std::cin, path);

    // 保存原始图片的尺寸和通道信息
    int width;
    int height;
    int channels;

    // 初始化灰度极值
    // 灰度值的有效范围为 0～255
    int min_gray = 255;
    int max_gray = 0;


    // 保存最终生成的完整 ASCII 字符画
    // 先将字符画存储在内存中，
    // 等待用户确认后再写入磁盘
    std::string ascii_art;


    // ========================================================
    // 2. 图片读取与解码
    // ========================================================


    unsigned char* image = stbi_load(
        path.c_str(),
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

    // ASCII 字符映射表
    // 从高字符密度排列到低字符密度
    //
    // 索引 0：@
    // 索引 9：空格
    std::string chars = "@%#*+=-:. ";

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

    // 终端字符通常不是正方形，
    // 因此使用比例系数进行宽高补偿
    //
    // 0.5 是当前采用的经验值，
    // 实际比例取决于终端字体
    double aspect_ratio = 0.5;

    /*
     * 目标高度计算公式：
     *
     * target_height =
     * 原始高度 / 原始宽度
     * × 目标宽度
     * × 字符宽高补偿系数
     *
     * 将 height 转换为 double，
     * 避免整数除法提前丢失小数部分。
     */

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
    for(int gray :grays){
        if(gray<min_gray)
        min_gray = gray;
    }
    for(int gray :grays){
        if(gray>max_gray)
        max_gray = gray;
    }
    // ========================================================
    // 6. 输出图片处理统计信息
    // ========================================================

    std::cout << "Target width: " << target_width << "\n";
    std::cout << "Target height: " << target_height << "\n";
    std::cout << "Total regions: " << grays.size() << "\n";
    std::cout << "Min gray: " << min_gray << "\n";
    std::cout << "Max gray: " << max_gray << "\n";


    // ========================================================
    // 7. 线性对比度拉伸
    // ========================================================


    // 设置目标灰度范围
    int target_min_gray = 0;
    int target_max_gray = 255;

    // 保存对比度拉伸后的灰度数据
    std::vector<int> scaled_grays;

    // 遍历所有区域平均灰度
    for (int gray : grays) {

        // ----------------------------------------------------
        // 7.1 处理灰度完全相同的情况
        // ----------------------------------------------------

        // 如果最大灰度等于最小灰度，
        // 说明所有采样区域的灰度相同。
        //
        // 此时无法进行正常的线性映射，
        // 因为分母将变为 0。
        //
        // 因此直接保留原始灰度。

        if (min_gray == max_gray) {

            int scaled_gray = gray;

            scaled_grays.push_back(scaled_gray);
        }

        // ----------------------------------------------------
        // 7.2 正常执行线性对比度拉伸
        // ----------------------------------------------------

        else {

            int scaled_gray =
                (gray - min_gray)
                * (target_max_gray - target_min_gray)
                / (max_gray - min_gray)
                + target_min_gray;

            // 保存映射后的灰度值
            scaled_grays.push_back(scaled_gray);
        }
    }


    // ========================================================
    // 8. ASCII 字符映射与内存存储
    // ========================================================

    /*
     * ASCII Character Mapping
     *
     * 将灰度值映射到字符表中的索引。
     *
     * 字符表：
     * @ % # * + = - : . 空格
     *
     * 索引范围：0～9
     * 灰度范围：0～255
     *
     * 映射公式：
     *
     * char_index = scaled_gray × 9 / 255
     *
     * 灰度 0   → 索引 0 → @
     * 灰度 255 → 索引 9 → 空格
     *
     * TODO:
     * 后续将本部分封装到 ascii.cpp。
     */

    // 记录已经生成的字符数量
    long long char_count = 0;

    // 在统计信息与字符画之间添加空行
    std::cout << "\n";

    // 遍历对比度拉伸后的灰度数组
    for (int scaled_gray : scaled_grays) {

        // ----------------------------------------------------
        // 8.1 灰度值转换为字符索引
        // ----------------------------------------------------

        int char_index = scaled_gray * 9 / 255;

        // 根据索引获取对应的 ASCII 字符
        char pixel = chars[char_index];


        // ----------------------------------------------------
        // 8.2 输出字符并保存到内存
        // ----------------------------------------------------

        // 将当前字符输出到终端
        std::cout << pixel;

        // 将当前字符追加到字符串
        //
        // 此操作只修改内存中的 ascii_art，
        // 不会创建或修改磁盘文件
        ascii_art.push_back(pixel);

        // 更新已经生成的字符数量
        char_count++;


        // ----------------------------------------------------
        // 8.3 控制字符画换行
        // ----------------------------------------------------

        // 当字符数量能够被目标宽度整除时，
        // 说明当前行已经生成完成
        if (char_count % target_width == 0) {

            // 在终端中换行
            std::cout << "\n";

            // 在字符串中追加换行符
            ascii_art.push_back('\n');
        }
    }



    stbi_image_free(image);

    // 将指针设置为空，
    // 避免后续误用已经释放的内存地址
    image = nullptr;


    // ========================================================
    // 10. 询问用户是否保存字符画
    // ========================================================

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
        '\n'
    );

    // 保存用户的选择
    std::string select;

    std::cout << "\nDo you want to save this file?\n";
    std::cout << "yes or no: ";

    std::getline(std::cin, select);

    // --------------------------------------------------------
    // 10.1 用户选择不保存
    // --------------------------------------------------------

    if (select == "no") {

        std::cout << "File not saved.\n";

        // 此时尚未创建任何输出文件，
        // 因此不需要执行文件删除操作
        return 0;
    }

    // --------------------------------------------------------
    // 10.2 检测无效选择
    // --------------------------------------------------------

    if (select != "yes") {

        std::cout << "Invalid selection. File not saved.\n";

        return 1;
    }

    // 只有用户输入 yes，
    // 程序才会继续执行文件保存流程。


    // ========================================================
    // 11. 读取文件保存路径与安全检查
    // ========================================================

    /*
     * 文件保存安全原则：
     *
     * 1. 用户确认后才创建文件。
     * 2. 不允许使用空路径。
     * 3. 不允许直接覆盖原始图片。
     * 4. 检测目标路径是否已经存在。
     *
     * TODO:
     * 后续将文件保存逻辑封装到 file.cpp。
     */

    // 保存用户指定的输出路径
    std::string output_path;

    std::cout << "Enter save path: ";

    // 使用 getline() 读取完整路径，
    // 支持路径中包含空格
    std::getline(std::cin, output_path);


    // --------------------------------------------------------
    // 11.1 检测空路径
    // --------------------------------------------------------

    // empty() 返回 bool 类型：
    //
    // true：字符串为空
    // false：字符串不为空

    if (output_path.empty()) {

        std::cout << "Error: Save path cannot be empty.\n";

        return 1;
    }


    // --------------------------------------------------------
    // 11.2 防止直接覆盖原始图片
    // --------------------------------------------------------

    // 比较输入路径和输出路径的字符串内容
    //
    // 注意：
    // 字符串比较只能判断路径文本是否完全相同，
    // 不能独立判断两个不同路径是否指向同一个文件。

    if (output_path == path) {

        std::cout
            << "Error: Cannot overwrite the source image.\n";

        return 1;
    }


    // --------------------------------------------------------
    // 11.3 检测目标文件是否已经存在
    // --------------------------------------------------------

    // std::filesystem::exists()：
    //
    // true：目标路径存在
    // false：目标路径不存在
    //
    // 该功能需要 C++17 或更高版本。

    bool file_exists = std::filesystem::exists(output_path);

    if (file_exists == true) {

        std::cout << "Error: file already exists.\n";

        return 1;
    }

    // 注意：
    // 当前实现属于基础文件覆盖保护。
    //
    // 如果其他程序在检查完成后、文件打开前
    // 创建了同名文件，仍然存在覆盖风险。
    //
    // 后续可以引入原子性的独占文件创建机制。


    // ========================================================
    // 12. 创建并打开输出文件
    // ========================================================

    /*
     * std::ofstream：
     * Output File Stream
     *
     * 用于将数据从程序写入磁盘文件。
     *
     * 注意：
     * ofstream 默认可能清空已经存在的同名文件，
     * 因此必须先执行前面的文件安全检查。
     */

    std::ofstream file(output_path);

    // 检测文件是否成功打开
    if (file.fail()) {

        std::cout << "Failed to open output file.\n";

        return 1;
    }


    // ========================================================
    // 13. 写入完整 ASCII 字符画
    // ========================================================

    // ascii_art 已经保存完整的字符画，
    // 因此不需要重新遍历字符数组
    //
    // 直接将整个字符串写入文件
    file << ascii_art;

    // 关闭文件输出流
    //
    // close() 会尝试将缓冲区中剩余的数据写入文件，
    // 并释放文件流所使用的系统资源
    file.close();

    // 检查文件写入或关闭过程中是否发生错误
    if (file.fail()) {

        std::cout << "Failed to write output file.\n";

        return 1;
    }

    // 输出保存成功的信息
    std::cout << "File saved successfully.\n";
    std::cout << "Save path: " << output_path << "\n";


    // ========================================================
    // 14. 正常结束程序
    // ========================================================

    /*
     * 内存与资源管理：
     *
     * image：
     * 已经通过 stbi_image_free() 手动释放。
     *
     * grays、scaled_grays：
     * vector 对象，离开作用域后自动销毁。
     *
     * path、ascii_art、output_path：
     * string 对象，离开作用域后自动销毁。
     *
     * file：
     * ofstream 对象，已经主动关闭。
     *
     * 程序退出状态：
     * return 0：正常结束
     * return 1：异常或错误结束
     */

    return 0;
}
