#include <iostream>
#include <vector>


std::vector<int>contrast(
   const std::vector<int>& grays//const是为了读取而不会意外修改数据
   //& grays这样的话可以访问原始的列表，&这里表示声明引用
){
    int min_gray = 255;
    int max_gray = 0;
    int target_min_gray = 0;
    int target_max_gray = 255;
    std::vector<int> scaled_grays;


     for(int gray :grays){
        if(gray<min_gray)
        min_gray = gray;
    }
    for(int gray :grays){
        if(gray>max_gray)
        max_gray = gray;
    }
    std::cout << "Total regions: " << grays.size() << "\n";
    std::cout << "Min gray: " << min_gray << "\n";
    std::cout << "Max gray: " << max_gray << "\n";

    for (int gray : grays) {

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
    return scaled_grays;
}



