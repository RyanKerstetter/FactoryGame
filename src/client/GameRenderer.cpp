#include "GameRenderer.h"
#include "utils/Util.h"
#include "Global.h"
#include <iostream>

GameRenderer::GameRenderer(Vector2 size,Vector2& camera ,ClientWorldManager& wm)
 : Component(size), wm(wm), camera(camera) {}

void GameRenderer::render(Vector2 offset, float opacity){
    //std::cout << "Rendering" << std::endl;
    Vector2 screenTL = {0,0};
    Vector2 screenBR = {size.x,size.y};

    Rectangle screenRect = {screenTL.x,screenTL.y,screenBR.x - screenTL.x,screenBR.y - screenTL.y};

    Rectangle tileRect = screen_to_tile(
        screenRect,Global::TILE_SIZE,Global::TILE_SIZE,
        Global::WINDOW_WIDTH,Global::WINDOW_HEIGHT,
        camera.x,camera.y
    );

    //std::cout << "TileRect" << tileRect.x << "," << tileRect.y << "," << tileRect.width << "," << tileRect.height << std::endl;

    int chunkCountX = std::ceil(tileRect.width / Chunk::CHUNK_SIZE) + 1;
    int chunkCountY = std::ceil(tileRect.height / Chunk::CHUNK_SIZE) + 1;

    int xStartChunk = std::floor(tileRect.x / Chunk::CHUNK_SIZE);
    int yStartChunk = std::floor(tileRect.y / Chunk::CHUNK_SIZE);

    for(int x = 0; x < chunkCountX;x++){
        for(int y = 0; y < chunkCountY;y++){
            int chunkX = x + xStartChunk;
            int chunkY = y + yStartChunk;

            //std::cout << "Chunk " << chunkX << "," << chunkY << std::endl;
            Chunk& chunk = wm.GetChunk(chunkX,chunkY);
            int localXStart = std::max(0.0f, tileRect.x - chunkX * Chunk::CHUNK_SIZE);
            int localYStart = std::max(0.0f, tileRect.y - chunkY * Chunk::CHUNK_SIZE);
            for(int localX= localXStart; localX < Chunk::CHUNK_SIZE;localX++){
                for(int localY= localYStart; localY < Chunk::CHUNK_SIZE;localY++){
                    TileData& td = chunk.GetTile(localX,localY);
                    if(td.offset >= TileManager::MAX_TILE_COUNT)
                        continue;
                    int globalX = chunkX * Chunk::CHUNK_SIZE + localX;
                    int globalY = chunkY * Chunk::CHUNK_SIZE + localY;
                    Rectangle gameTileRect = {globalX,globalY,1,1};
                    Rectangle screenTileRect = tile_to_screen(
                        gameTileRect,Global::TILE_SIZE,Global::TILE_SIZE,
                        Global::WINDOW_WIDTH,Global::WINDOW_HEIGHT,
                        camera.x,camera.y
                    );

                    Tile& t = wm.tiles[td.offset];
                    if(t.renderComponent){
                        t.renderComponent->Render(&t,screenTileRect);
                    }
                }
            }
        }
    }
}