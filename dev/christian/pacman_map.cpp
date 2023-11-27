// pacman_map.cpp
#pragma once
#include "pacman_map.h"

void PacmanMap::addTile()
{

};

PacmanMap::PacmanMap() :
    m_floors(PacmanConfigs::height),
    m_rows(PacmanConfigs::rows),
    m_cols(PacmanConfigs::cols)
{};

Map* PacmanMap::buildEmptyMap() override
{
    for (int i = 0; i < m_floors; i++)
    {
        m_tilesOfMap[i][0][0] = new CornerTile(270);
        
    }
    

    
    
}

Tile* getTile(uint8_t floor, uint8_t row, uint8_t col) const override
{

}
bool assignLightsToTiles() override
{

}
bool upgradeLightsToLampPosts() override;