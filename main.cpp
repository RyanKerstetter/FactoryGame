#include "raylib.h"
#include "utils/JobQueue.h"
#include <iostream>
#include <thread>
#include <cmath>
#include "utils/Bitmap.h"
#include "WorldManager.h"
#include "Global.h"
#include "ryanUI/UI.h"
#include "GameRenderer.h"
#include <atomic>
#include "tiles/Miner.h"

WorldManager worldManager;
JobQueue* jobQueue = nullptr;

constexpr int updateTPS = 20;
constexpr double dt = 1 / updateTPS;
inline int renderFPS = 60;
inline std::atomic<bool> running = true;

Vector2 cameraPosition = {0,0};
Vector2 lastCameraPosition = {0,0};

void UpdateThread(){
    using namespace std::chrono;
    const nanoseconds tick = duration_cast<nanoseconds>(duration<double>(dt));
    auto next = high_resolution_clock::now() + tick;
    
    std::vector<char> eventBuffer;
    eventBuffer.resize(4096);
    BufferSerializer eventSerializer(eventBuffer);

    
    while (running) {
        worldManager.Update(static_cast<float>(dt), eventSerializer);
        std::this_thread::sleep_until(next);
        next += tick;
        auto now = high_resolution_clock::now();
        if (now > next) next = now + tick; // avoid drift if update took too long
    }
}


int main() {
    InitWindow(Global::WINDOW_WIDTH, Global::WINDOW_HEIGHT, "Raylib Starter - NetworkGame");
    SetTargetFPS(60);

    ryanUI::Init(Global::WINDOW_WIDTH,Global::WINDOW_HEIGHT);

    InitSprites();
    

    std::shared_ptr<GameRenderer> gameRenderer = ryanUI::Create<GameRenderer>(
        Vector2{Global::WINDOW_WIDTH,Global::WINDOW_HEIGHT},cameraPosition,worldManager);
    ryanUI::root->AddChild(gameRenderer);
    // Choose number of worker threads in main: (hardware_concurrency - 2), min 1
    int threads = std::max((int)std::thread::hardware_concurrency() - 2,1);
    jobQueue = new JobQueue(static_cast<int>(threads));

    std::thread updater(UpdateThread);

    std::cout << "Registering Tile" << std::endl;
    TileOffset t = worldManager.tileManager.RegisterTile(Miner::Create());
    worldManager.GetTile(0,0) = TileData{t};
    std::cout << "Registered Tile" << std::endl;

    while (!WindowShouldClose()) { // Detect window close button or ESC key
        BeginDrawing();
        ClearBackground({70,67,87,255});
        ryanUI::Draw();
        EndDrawing();
    }

    running.store(false);

    CloseWindow();

    updater.join();
    return 0;
}


