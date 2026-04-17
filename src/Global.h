#pragma once
#include <unordered_map>
#include "Sprite.h"
#include "Tile.h"
#include <string>

struct StaticTileData {
        Sprite sprite;
        std::string name;
    };

namespace Global{
    constexpr int WINDOW_WIDTH = 800;
    constexpr int WINDOW_HEIGHT = 600;

    constexpr int TILE_SIZE = 32;
}
