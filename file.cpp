#include "include/file.h"
#include <iostream>
#include <fstream>
#include <filesystem>


bool save_ascii(
    const std::string& ascii_art,
    const std::string& output_path,
    const std::string& source_path
) {
    

    if (output_path.empty()) {

        std::cout << "Error: Save path cannot be empty.\n";

        return false;
    }




    if (output_path == source_path) {

        std::cout
            << "Error: Cannot overwrite the source image.\n";

        return false;
    }


    // --------------------------------------------------------
    // 检测目标文件是否已经存在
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

        return false;
    }



    std::ofstream file(output_path);

    // 检测文件是否成功打开
    if (file.fail()) {

        std::cout << "Failed to open output file.\n";

        return false;
    }


    // ========================================================
    //  写入完整 ASCII 字符画
    // ========================================================

    file << ascii_art;

    file.close();

    // 检查文件写入或关闭过程中是否发生错误
    if (file.fail()) {

        std::cout << "Failed to write output file.\n";

        return false;
    }
    return true;
}