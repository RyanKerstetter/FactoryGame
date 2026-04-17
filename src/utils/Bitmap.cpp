#include "Bitmap.h"
#include <cmath>
#include <iostream>

Bitmap::Bitmap(size_t bitCount){
    this->bitCount = bitCount;
    int bytesCount = std::ceil(bitCount / 8.0f);
    bytes = new char[bytesCount];
    for(int i = 0; i < bitCount;i++){
        Write(i,false);
    }
}

bool Bitmap::Read(size_t toRead){

    int byte = toRead / 8;
    int bit = toRead % 8;

    char value = bytes[byte];
    char result = value & (1 >> bit);

    //std::cout << "Read:  Byte:" << byte << " Bit:" << bit << std::endl;

    return result;
}


void Bitmap::Write(size_t offset,bool toWrite){

    int byte = offset / 8;
    int bit = offset % 8;

    //std::cout << "Write: Byte:" << byte << " Bit:" << bit << std::endl;

    char value = bytes[byte];
    if (toWrite) {
        value |= (1 << bit); // Set the bit
    } else {
        value &= ~(1 << bit); // Clear the bit
    }
    bytes[byte] = value;
}
