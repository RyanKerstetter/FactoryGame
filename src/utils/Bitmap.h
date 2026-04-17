#pragma once
#include <stdio.h>

class Bitmap {
    char* bytes;
    size_t bitCount;
public:

    Bitmap(size_t bitcount);

    bool Read(size_t offset);
    void Write(size_t offset, bool toWrite);
};