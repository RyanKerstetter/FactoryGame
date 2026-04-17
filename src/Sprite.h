#pragma once
#include <raylib.h>
#include <unordered_map>
#include <string>

struct Sprite {
    Texture2D source;
    Rectangle sourceRect;
};

struct RenderDetails{
    float rotation = 0;
    bool flipX = false;
    bool flipY = false;
};

inline void DrawSprite(Sprite s, Rectangle drawPosition, RenderDetails details = {}, Color tint = WHITE) {
    Rectangle sourceRect = s.sourceRect;

    if (details.flipX) sourceRect.width = -sourceRect.width;
    if (details.flipY) sourceRect.height = -sourceRect.height;

    Vector2 origin = {drawPosition.width / 2.0f, drawPosition.height / 2.0f};

    Rectangle centeredDest = {
        drawPosition.x + origin.x,
        drawPosition.y + origin.y,
        drawPosition.width,
        drawPosition.height
    };

    DrawTexturePro(s.source, sourceRect, centeredDest, origin, details.rotation, tint);
}

inline std::unordered_map<std::string,Sprite> sprites;

inline void InitSprites(){
    Texture2D tileSpritesheet = LoadTexture("res/TileSpritesheet.png");
    sprites["belt_1"] = Sprite{tileSpritesheet,{0,0,16,16}};
    sprites["belt_2"] = Sprite{tileSpritesheet,{0,16,16,16}};
    sprites["belt_3"] = Sprite{tileSpritesheet,{0,32,16,16}};
    sprites["belt_4"] = Sprite{tileSpritesheet,{0,48,16,16}};
    sprites["router1"] = Sprite{tileSpritesheet,{0,64,16,16}};
    sprites["belt_extractor_1"] = Sprite{tileSpritesheet,{0,80,16,16}};
    sprites["belt_extractor_2"] = Sprite{tileSpritesheet,{0,96,16,16}};
    sprites["belt_extractor_3"] = Sprite{tileSpritesheet,{0,112,16,16}};
    sprites["belt_extractor_4"] = Sprite{tileSpritesheet,{0,128,16,16}};
    sprites["pipe_lr"] = Sprite{tileSpritesheet,{16,0,16,16}};
    sprites["pipe_lr_connection"] = Sprite{tileSpritesheet,{16,16,16,16}};
    sprites["pipe_ud"] = Sprite{tileSpritesheet,{16,32,16,16}};
    sprites["pipe_ud_connection"] = Sprite{tileSpritesheet,{16,48,16,16}};
    
    sprites["furnace_off"] = Sprite{tileSpritesheet,{32,0,16,32}};
    sprites["drill"] = Sprite{tileSpritesheet,{32,32,16,16}};
    sprites["barrel"] = Sprite{tileSpritesheet,{32,48,16,16}};
    sprites["water_pump"] = Sprite{tileSpritesheet,{32,64,16,16}};

    sprites["furnace_on"] = Sprite{tileSpritesheet,{48,0,16,32}};
    sprites["crusher"] = Sprite{tileSpritesheet,{64,0,16,32}};
    sprites["assembler"] = Sprite{tileSpritesheet,{80,0,16,32}};
    sprites["metal_press"] = Sprite{tileSpritesheet,{96,0,16,32}};
    sprites["wall"] = Sprite{tileSpritesheet,{112,0,16,32}};

    sprites["pattern_crafter_flat"] = Sprite{tileSpritesheet,{64,128,16,16}};
    sprites["tank_flat"] = Sprite{tileSpritesheet,{80,128,16,16}};
    sprites["crusher_flat"] = Sprite{tileSpritesheet,{96,128,16,16}};
    sprites["miner_flat"] = Sprite{tileSpritesheet,{112,128,16,16}};
    sprites["oil_pump_flat"] = Sprite{tileSpritesheet,{128,128,16,16}};
    sprites["water_pump_flat"] = Sprite{tileSpritesheet,{144,128,16,16}};

    sprites["infuser_flat"] = Sprite{tileSpritesheet,{64,144,16,16}};
    sprites["assembler_flat"] = Sprite{tileSpritesheet,{80,144,16,16}};
    sprites["press_flat"] = Sprite{tileSpritesheet,{96,144,16,16}};
    sprites["cutter_flat"] = Sprite{tileSpritesheet,{112,144,16,16}};
    sprites["furnace_off_flat"] = Sprite{tileSpritesheet,{128,144,16,16}};
    sprites["furnace_on_flat"] = Sprite{tileSpritesheet,{144,144,16,16}};

    Texture2D itemSpritesheet = LoadTexture("res/ItemSpritesheet.png");
    sprites["coal"] = Sprite{itemSpritesheet,{0,0,16,16}};

    sprites["iron_ore"] = Sprite{itemSpritesheet,{0,16,16,16}};
    sprites["iron_bar"] = Sprite{itemSpritesheet,{16,16,16,16}};
    sprites["iron_rod"] = Sprite{itemSpritesheet,{32,16,16,16}};
    sprites["iron_gear"] = Sprite{itemSpritesheet,{48,16,16,16}};
    sprites["iron_plate"] = Sprite{itemSpritesheet,{64,16,16,16}};
    
    sprites["copper_ore"] = Sprite{itemSpritesheet,{0,32,16,16}};
    sprites["copper_bar"] = Sprite{itemSpritesheet,{16,32,16,16}};
    sprites["copper_rod"] = Sprite{itemSpritesheet,{32,32,16,16}};
    sprites["copper_gear"] = Sprite{itemSpritesheet,{48,32,16,16}};
    sprites["copper_plate"] = Sprite{itemSpritesheet,{64,32,16,16}};
    sprites["copper_wire"] = Sprite{itemSpritesheet,{80,32,16,16}};

    sprites["tin_ore"] = Sprite{itemSpritesheet,{0,48,16,16}};
    sprites["tin_ingot"] = Sprite{itemSpritesheet,{16,48,16,16}};

    Image img = GenImageColor(1,1,{0,0,0,0});
    Texture2D blank = LoadTextureFromImage(img);
    sprites["blank"] = Sprite{blank,{0,0,1,1}};

}