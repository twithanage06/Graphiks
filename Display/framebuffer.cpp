#include "framebuffer.hpp"
#include <cstdint>
#include <utility>
#include <cstdlib>

uint16_t framebuffer[SCREEN_HEIGHT][SCREEN_WIDTH];
const uint8_t digits[10][8] = {
    {0x1C, 0x22, 0x26, 0x2A, 0x32, 0x22, 0x22, 0x1C}, 
    {0x08, 0x18, 0x28, 0x08, 0x08, 0x08, 0x08, 0x3E}, 
    {0x1C, 0x22, 0x02, 0x04, 0x08, 0x10, 0x20, 0x3E}, 
    {0x1C, 0x22, 0x02, 0x0C, 0x02, 0x02, 0x22, 0x1C}, 
    {0x04, 0x0C, 0x14, 0x24, 0x3E, 0x04, 0x04, 0x04}, 
    {0x3E, 0x20, 0x20, 0x3C, 0x02, 0x02, 0x22, 0x1C}, 
    {0x0C, 0x10, 0x20, 0x20, 0x3C, 0x22, 0x22, 0x1C}, 
    {0x3E, 0x02, 0x04, 0x08, 0x10, 0x10, 0x10, 0x10}, 
    {0x1C, 0x22, 0x22, 0x1C, 0x22, 0x22, 0x22, 0x1C}, 
    {0x1C, 0x22, 0x22, 0x1E, 0x02, 0x02, 0x04, 0x18}, 
};

uint16_t rgb565(uint8_t r, uint8_t g, uint8_t b){
    r = r >> 3;
    g = g >> 2;
    b = b >> 3;
    return static_cast<uint16_t>((r << 11) | (g << 5) | b);
}

void drawPixel(int x, int y, uint16_t colour) {
    if (x < 0 || x >= SCREEN_WIDTH || y < 0 || y >= SCREEN_HEIGHT) {
        return;   
    }
    framebuffer[y][x] = colour;
}

void fillRect(int x, int y, int w, int h, uint16_t colour){
    for (int i = 0; i<h ; i++){
        int row = y + i;
        for(int j=0; j<w; j++){
            int column = x + j;
            drawPixel(column,row,colour);
        }
    }
}

void drawLine(int x0, int y0, int x1, int y1, uint16_t colour){
    bool steep = false;
    if (std::abs(y1-y0) > std::abs(x1-x0)){
        steep = true;
    }
    if (steep) {
        std::swap(x0,y0);
        std::swap(x1,y1);
    }
    if (x1 < x0){
        std::swap(x0, x1);
        std::swap(y0,y1);
    }

    int step = 0;
    int x = x0;
    int y = y0;
    int dx = x1 - x0;
    int dy = y1 - y0;
    if (dy < 0){
        step = -1;
    }
    else {
        step = 1;
    }
    dy = std::abs(dy);
    int D = 2*dy -dx;
    for (int i=0; i<= dx; i++){
        if (steep) {
            drawPixel(y, x, colour);
        } 
        else {
            drawPixel(x, y, colour);
        }
        if (D > 0){
            y += step;            
            D -= 2*dx;
        }
        D += 2*dy;
        x += 1;
        
    }
}

  
void drawChar(int x, int y, char c, uint16_t colour){
    if (c < '0' || c > '9') {
        return;
    }

    const uint8_t* glyph = digits[c - '0'];

    for (int j = 0; j < 8; j++){ 
        for (int i = 0; i < 8; i++){ 
            if (glyph[j] & (0x80 >> i)) {
                drawPixel(x + i, y + j, colour);
            }
        }
    }
}
void clearRect(){
    fillRect(0,0,SCREEN_WIDTH,SCREEN_HEIGHT,rgb565(255, 255, 255));
}
