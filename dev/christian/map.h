// pacman_map.h
#pragma once
#include <iostream>
#include <map>
#include <vector>

#include "tile.h"
#include "light.h"

class Map 
{
    private:

        uint8_t m_floors;
        uint8_t m_rows;
        uint8_t m_cols;
        std::map<Tile*, std::vector<Light*>> m_lightsOfTiles;
        std::vector<std::vector<std::vector<Tile*>>> m_tilesOfMap;
    
    private:

        void addTile();

    protected:
    
    public:
        Map(uint8_t floors, uint8_t rows, uint8_t cols);
        void printMap() const;
        virtual Map* buildEmptyMap() {};
        virtual Tile* getTile(uint8_t floor, uint8_t row, uint8_t col) const = 0;
        virtual bool assignLightsToTiles() {};
        virtual bool upgradeLightsToLampPosts() {};

        
};

class PacmanMap : public Map
{
    private:

        uint8_t m_floors;
        uint8_t m_rows;
        uint8_t m_cols;
        std::map<Tile*, std::vector<Light*>> m_lightsOfTiles;
        std::vector<std::vector<std::vector<Tile*>>> m_tilesOfMap;
    
    private:

        void addTile();

    protected:
    
    public:

        PacmanMap();
        Map* buildEmptyMap() override;
        Tile* getTile(uint8_t floor, uint8_t row, uint8_t col) const override;
        bool assignLightsToTiles() override;
        bool upgradeLightsToLampPosts() override;

        
};


namespace PacmanConfigs 
{
    uint8_t rows = 3;
    uint8_t cols = 3;
    uint8_t height = 3;

    std::vector<std::vector<std::vector<std::vector<int>>>> LightsOfTilesOfMap(
        height, std::vector<std::vector<std::vector<int>>> (
            rows, std::vector<std::vector<int>> (
                cols, std::vector<int>(
                    0, 0)
            )
        )
    );

    void initializePacmanMap()
    {
        for (int i = 0; i < height; i++)
        {
            LightsOfTilesOfMap[i][0][0] = {8, 7, 6, 5, 4, 3, 2, 1, 0};
            LightsOfTilesOfMap[i][0][1] = {88, 87, 86, 85, 84, 83, 82, 81, 80};
            LightsOfTilesOfMap[i][0][2] = {79, 78, 77, 76, 75, 74, 73, 72, 71};
            LightsOfTilesOfMap[i][1][0] = {17, 16, 15, 14, 13, 12, 11, 10, 9, 50, 51, 52, 53};
            LightsOfTilesOfMap[i][1][1] = {54, 55, 56, 57, 58, 59, 60, 61, 62};
            LightsOfTilesOfMap[i][1][2] = {70, 69, 68, 67, 49, 48, 47, 46, 45, 66, 65, 64, 63};
            LightsOfTilesOfMap[i][2][0] = {26, 25, 24, 23, 22, 21, 20, 19, 18};
            LightsOfTilesOfMap[i][2][1] = {27, 28, 29, 30, 31, 32, 33, 34, 35};
            LightsOfTilesOfMap[i][2][2] = {44, 43, 42, 41, 40, 39, 38, 37, 36};
        



        }
    }

    void printMap()
    {
        for (int i = 0; i < height; i++)
        {
            for ( int h = 0; h < rows; h++)
            {
                for (int j = 0; j < cols; j++)
                {
                        for (auto v : LightsOfTilesOfMap[i][h][j])
                        {
                            std::cout << v << ", ";
                        }
                        std::cout << std::endl;
                }
            }
        }
    }
}