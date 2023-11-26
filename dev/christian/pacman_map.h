// pacman_map.h
#pragma once
#include <iostream>

#ifdef DEBUG
#include <iostream>
#endif


uint8_t rows = 3;
uint8_t cols = 3;
uint8_t height = 3;

std::vector<std::vector<std::vector<std::vector<int>>>> LightsOfTilesOfMap(
    height, std::vector<std::vector<std::vector<int>>> (
        rows, std::vector<std::vector<int>> (
            cols, std::vector<int>(
                18, 0)
        )
    )
);

void initializePacmanMap()
{
    for (int i = 0; i < height; i++)
    {
        LightsOfTilesOfMap[i][1][1] = {8, 7, 6, 5, 4, 3, 2, 1, 0};
        LightsOfTilesOfMap[i][1][2] = {88, 87, 86, 85, 84, 83, 82, 81, 80};
        LightsOfTilesOfMap[i][1][3] = {79, 78, 77, 76, 75, 74, 73, 72, 71};
        LightsOfTilesOfMap[i][2][1] = {17, 16, 15, 14, 13, 12, 11, 10, 9, 50, 51, 52, 53};
        LightsOfTilesOfMap[i][2][2] = {54, 55, 56, 57, 58, 59, 60, 61, 62};
        LightsOfTilesOfMap[i][2][3] = {70, 69, 68, 67, 49, 48, 47, 46, 45, 66, 65, 64, 63};
        LightsOfTilesOfMap[i][3][1] = {26, 25, 24, 23, 22, 21, 20, 19, 18};
        LightsOfTilesOfMap[i][3][2] = {27, 28, 29, 30, 31, 32, 33, 34, 35};
        LightsOfTilesOfMap[i][3][3] = {44, 43, 42, 41, 40, 39, 38, 37, 36};
    }

    #ifdef DEBUG
    for ( int h = 0; i < rows; h++)
    {
        for (int j = 0; i < cols, j++)
        {
                std::cout << LightsOfTilesOfMap[i][h][j] << ", \t" 
        }
    }
    cout << "\n"
    #endif
}





