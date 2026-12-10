#include <iostream>
#include <string>

#define STB_IMAGE_IMPLEMENTATION
#include "include/stb_image.h"

int main(){
    std::string path;

    std::cout<<"Enter image path: ";
    std::getline(std::cin,path);

    int width;
    int height;
    int channels;

    //读取图片  
    unsigned char* image = stbi_load(path.c_str(),&width,&height,&channels,3);

    if (image == nullptr){
        std::cout<<"Failed to load image\n";
        return 1;
    }
    
    std::cout<<"Width:"<<width<<"\n";
    std::cout<<"Height:"<<height<<"\n";
    std::cout<<"Channels:"<<channels<<"\n";
    
    std::string chars="@%#*+=-:. ";

    int target_width = 100;
    int target_height = (double)height/width*target_width;

    double step_y = (double)height / target_height;
    double step_x = (double)width / target_width;

    for (int y = 0; y < target_height; y++) {
        for (int x = 0; x < target_width; x++) {
            
            int source_x = x * step_x;//原图像素的横坐标
            int source_y = y * step_y;
            
            int index = (source_y * width + source_x) * 3;
            int r = image[index];
            int g = image[index+1];
            int b = image[index+2];
            int gray = 0.299 * r + 0.587 * g + 0.114 * b;//常用灰度加权公式

            int char_index = gray*9/255;
            char pixel = chars[char_index];
            std::cout<<pixel;
        }
        std::cout<<"\n";
    }
        //释放图片占用内存
    stbi_image_free(image);
    
    return 0;
}