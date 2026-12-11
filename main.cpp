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
        stbi_image_free(image);
        return 1;
    }
    
    std::cout<<"Width:"<<width<<"\n";
    std::cout<<"Height:"<<height<<"\n";
    std::cout<<"Channels:"<<channels<<"\n";
    
    std::string chars="@%#*+=-:. ";

    int target_width = 100;

    if (width < 100) {
        std::cout << "Image width must be at least 100 pixels.\n";
        stbi_image_free(image);
        return 1;
    }

    double aspect_ratio = 0.5;//终端字符宽度与高度的比值

    int target_height = (double)height/width*target_width*aspect_ratio;
    if (target_height<1){
        target_height=1;
    }
    double step_y = (double)height / target_height;
    double step_x = (double)width / target_width;

    for (int y = 0; y < target_height; y++) {
        for (int x = 0; x < target_width; x++) {
            
            int start_x = (long long)x* width/target_width;
            int end_x = (long long)(x+1)*width/target_width;

            int start_y = (long long)y* height/target_height;
            int end_y = (long long)(y+1)*height/target_height;
            
            int sum = 0;

            for (int sy = start_y;sy<end_y;sy++){
                for (int sx = start_x;sx<end_x;sx++){
                    int index = (sy * width + sx)*3;
                    int r = image [index];
                    int g = image[index+1];
                    int b = image [index+2];
                    int gray = 0.299 * r + 0.587 * g + 0.114 * b;
                    sum =sum + gray;
                }
            }

            int count = (end_y-start_y)*(end_x-start_x);

            int average = sum/count;

            int char_index = average*9/255;
            char pixel = chars[char_index];
            std::cout<<pixel;
        }
        std::cout<<"\n";
    }
        //释放图片占用内存
    stbi_image_free(image);
    
    return 0;
}