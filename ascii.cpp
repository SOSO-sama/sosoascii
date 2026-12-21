#include <iostream>
#include "include/ascii.h"


std::string ascii_mapping(
    const std::vector<int>& scaled_grays,
    int target_width
){
    std::string ascii_art;
    std::string chars = "@%#*+=-:. ";
    long long char_count = 0;
    std::cout << "\n";
    for (int scaled_gray : scaled_grays) {
        int char_index = scaled_gray * 9 / 255;
        char pixel = chars[char_index];


        ascii_art.push_back(pixel);//向字符串末尾追加字符

        // 更新已经生成的字符数量
        char_count++;


        if (char_count % target_width == 0) {

            // 在字符串中追加换行符
            ascii_art.push_back('\n');
        }
    }
    return ascii_art;
}