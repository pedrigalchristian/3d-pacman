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
        Map();
        Map(uint8_t floors, uint8_t rows, uint8_t cols);
        void printMap() const;
        virtual Map* buildEmptyMap() {};
        virtual Tile* getTile(uint8_t floor, uint8_t row, uint8_t col) const = 0;
        virtual bool assignLightsToTiles() {};
        virtual bool upgradeLightsToLampPosts() {};

        
};
