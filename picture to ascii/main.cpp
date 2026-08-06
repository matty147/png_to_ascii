#include "main.h"
#define STB_IMAGE_IMPLEMENTATION
#include "stb_image.h"
#include "string"
#include <iostream>
#include <windows.h>

int main() {
    int width, height, channels, ascii_size = 512, block_size_w, block_size_h;

    const char* ascii_characters = "$@B%8&WM#*oahkbdpqwmZO0QLCJUYXzcvunxrjft/\\|()1{}[]?-_+~<>i!lI;:,\"^'.` ";

    unsigned char* img = stbi_load("pictures/image.png", &width, &height, &channels, 1);

    if (img == NULL) {
        printf("Error: Could not load image.\n");
        return 1;
    }else printf("Success! Size: width %d, height %d, Channels: %d\n",width, height, channels );

    if (ascii_size >= width || ascii_size >= height) ascii_size = min(width / 2, height / 2);

    block_size_w = max(1, width / ascii_size);
    block_size_h = max(1, block_size_w * 2);

    printf("\n");
    for (int y = 0; y < height;y += block_size_h)
    {
        for (int x = 0; x < width; x += block_size_w)
        {
            int index = (y * width + x);
            float aprox_value = apromixate_color_value(img, index,block_size_w, block_size_h, width, height);
            int position = (aprox_value / 255) * (strlen(ascii_characters) -1);
            char c = ascii_characters[position];
            printf("%c",c);
        }
        printf("\n");
    }
    stbi_image_free(img);
    return 0;
}

float apromixate_color_value(unsigned char* img, int start_pos, int width,int height, int pic_width, int pic_height)
{
    int start_x = start_pos % pic_width;
    int start_y = start_pos / pic_width;
    if (start_x + width > pic_width)  width = pic_width - start_x;
    if (start_y + height > pic_height) height = pic_height - start_y;

    int aprox_value = 0, count = 0;
    for (int y = 0; y < height; y++)
    {
        for (int x = 0; x < width; x++)
        {
            count++;
            aprox_value += img[start_pos + (pic_width * y) + x];
        }
    }

    if (count == 0) return 0;
    return ((float)aprox_value / count);
}