#include "ServerWorldManager.h"
#include "Global.h"
#include "utils/Util.h"
#include <cmath>
#include <iostream>


ServerWorldManager::ServerWorldManager(){
    
}

Chunk& ServerWorldManager::GetChunk(int chunkX, int chunkY){

    //std::cout << "WoldManager::GetChunk:" << chunkX << "," << chunkY << std::endl;
    ChunkCoordinate cc = ChunkCoordFromPosition(chunkX,chunkY);

    if(chunks.find(cc) == chunks.end()){
        // chunk doesn't exist, generate it
        LoadChunk(chunkX, chunkY);
    }

    return chunks[cc];
}

TileData ServerWorldManager::GetTile(int globalX, int globalY){
    //std::cout << "WoldManager::GetTile:" << globalX << "," << globalY << std::endl;
    ChunkCoordinate cc = ChunkCoordFromPosition(globalX,globalY);
    int localX = globalX % Chunk::CHUNK_SIZE;
    int localY = globalY % Chunk::CHUNK_SIZE;

    Chunk& chunk = GetChunk(cc.x, cc.y);

    return chunk.GetTile(localX, localY);
}

TileData ServerWorldManager::GetTileChunk(Chunk& chunk, int localX, int localY){
    return chunk.GetTile(localX,localY);
}

void ServerWorldManager::SetTile(TileData td,int globalX, int globalY){
    //std::cout << "WoldManager::GetTile:" << globalX << "," << globalY << std::endl;
    ChunkCoordinate cc = ChunkCoordFromPosition(globalX,globalY);
    int localX = globalX % Chunk::CHUNK_SIZE;
    int localY = globalY % Chunk::CHUNK_SIZE;

    Chunk& chunk = GetChunk(cc.x, cc.y);
    SetTileChunk(td,chunk,localX,localY);
}

void ServerWorldManager::SetTileChunk(TileData td,Chunk& chunk, int localX, int localY){
    chunk.GetTile(localX,localY) = td;

    // TODO when a new tile is set update all players that are currently loading the chunk
}


void ServerWorldManager::LoadChunk(int chunkX, int chunkY){
    GenerateChunk(chunkX,chunkY);
}

void ServerWorldManager::GenerateChunk(int chunkX, int chunkY){
    //std::cout << "WorldManager::GenerateChunk:" << chunkX << "," << chunkY << std::endl;
    // placeholder: generate a chunk with all air tiles
    ChunkCoordinate coord = {chunkX,chunkY};
    chunks[coord] = Chunk();
    chunks[coord].coord = coord;
    Chunk& chunk = chunks[coord];
    for(size_t i = 0; i < chunk.data.size(); ++i){
        chunk.data[i] = TileData{TileManager::MAX_TILE_COUNT};
    }
}

void ServerWorldManager::Update(float deltaTime,Serializer& eventSerializer){
    for(TileOffset to : tileManager.allTiles){
        Tile& t = tileManager.tiles[to];
        if(t.updateComponent){
            t.updateComponent->Update(&t,deltaTime, eventSerializer);
        }
    }
}

