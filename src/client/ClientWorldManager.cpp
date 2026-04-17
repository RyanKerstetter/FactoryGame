#include "ClientWorldManager.h"
#include "Global.h"
#include "utils/Util.h"
#include <cmath>
#include <iostream>


ClientWorldManager::ClientWorldManager(){
    
}

Chunk& ClientWorldManager::GetChunk(int chunkX, int chunkY){

    //std::cout << "WoldManager::GetChunk:" << chunkX << "," << chunkY << std::endl;
    ChunkCoordinate cc = ChunkCoordFromPosition(chunkX,chunkY);

    if(chunks.find(cc) == chunks.end()){
        // chunk doesn't exist, generate it
        LoadChunk(chunkX, chunkY);
    }

    return chunks[cc];
}

TileData ClientWorldManager::GetTile(int globalX, int globalY){
    //std::cout << "WoldManager::GetTile:" << globalX << "," << globalY << std::endl;
    ChunkCoordinate cc = ChunkCoordFromPosition(globalX,globalY);
    int localX = globalX % Chunk::CHUNK_SIZE;
    int localY = globalY % Chunk::CHUNK_SIZE;

    Chunk& chunk = GetChunk(cc.x, cc.y);

    return chunk.GetTile(localX, localY);
}

TileData ClientWorldManager::GetTileChunk(Chunk& chunk, int localX, int localY){
    return chunk.GetTile(localX,localY);
}

void ClientWorldManager::SetTile(TileData td,int globalX, int globalY){
    //std::cout << "WoldManager::GetTile:" << globalX << "," << globalY << std::endl;
    ChunkCoordinate cc = ChunkCoordFromPosition(globalX,globalY);
    int localX = globalX % Chunk::CHUNK_SIZE;
    int localY = globalY % Chunk::CHUNK_SIZE;

    Chunk& chunk = GetChunk(cc.x, cc.y);
    SetTileChunk(td,chunk,localX,localY);
}

void ClientWorldManager::SetTileChunk(TileData td,Chunk& chunk, int localX, int localY){
    chunk.GetTile(localX,localY) = td;
}


void ClientWorldManager::LoadChunk(int chunkX, int chunkY){
    
}

void ClientWorldManager::Update(float deltaTime){
    
}

