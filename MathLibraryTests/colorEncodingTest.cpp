#include <iostream>
#include <cassert>
#include <bitset>
#include "Color.h" 

using namespace MathClasses;

void TestColorAnswers()
{
    
    const uint64_t totalColors = 256ull * 256 * 256 * 256;
    assert(totalColors == 4294967296);
    std::cout << "Q1 Passed:" << totalColors << std::endl;

    unsigned char min = 0;
    unsigned char max = 255;
    unsigned int range = max - min + 1;
    assert(min == 0 && max == 255 && range == 256);
    std::cout << "Q2 Passed: Min = " << (int)min << ", Max = " << (int)max << ", Range = " << range << std::endl;
   
    unsigned char red = 94;
    std::bitset<8> redBinary(red);
    assert(redBinary.to_string() == "01011110");
    std::cout << "Q3 Passed:  " << redBinary << std::endl;
    
    Color colorRed(red, 0, 0, 0);
    uint32_t colorValue = (colorRed.r << 24) | (colorRed.g << 16) | (colorRed.b << 8) | colorRed.a;
    std::bitset<32> rgbaBinary(colorValue);
    assert(rgbaBinary.to_string() == "01011110000000000000000000000000");
    std::cout << "Q4 Passed: " << rgbaBinary << std::endl;

    assert(colorValue == 1577129984);
    std::cout << "Q5 Passed:  " << colorValue << std::endl;

    uint32_t greenShifted = colorValue >> 8;
    assert(greenShifted == 6160384);
    std::bitset<32> greenBinary(greenShifted);
    assert(greenBinary.to_string() == "00000000010111100000000000000000");
    std::cout << "Q6 Passed: Shifted to Green = " << greenShifted << ", Binary = " << greenBinary << std::endl;
    
    Color colorGreen(0, 94, 0, 0);
    uint32_t greenValue = (colorGreen.r << 24) | (colorGreen.g << 16) | (colorGreen.b << 8) | colorGreen.a;
    assert(greenValue == 6160384);
    std::bitset<32> greenBits(greenValue);
    assert(greenBits.to_string() == "00000000010111100000000000000000");
    std::cout << "Q7 Passed: Green value set = " << greenValue << ", Binary = " << greenBits << std::endl;

    std::cout << "\n All color tests passed.\n";
}

int main()
{
    TestColorAnswers();
    return 0;
}
