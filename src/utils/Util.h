#pragma once
#include <raylib.h>
#include <cmath>

inline Vector2 screen_to_tile(Vector2 screen_pos, float tile_width, float tile_height, float screen_width, float screen_height, float camera_x,float camera_y){
    float tile_x = (screen_pos.x - (screen_width / 2) + (tile_width / 2)) / tile_width + camera_x;
    float tile_y = (screen_pos.y - (screen_height / 2) + (tile_height / 2)) / tile_height + camera_y;
    return Vector2{std::floor(tile_x), std::floor(tile_y)};
}

inline Vector2 tile_to_screen(Vector2 tile_pos, float tile_width, float tile_height, float screen_width, float screen_height, float camera_x,float camera_y){
    float screen_x = ((tile_pos.x - camera_x) * tile_width) + (screen_width / 2) - (tile_width / 2);
    float screen_y = ((tile_pos.y - camera_y) * tile_height) + (screen_height / 2) - (tile_height / 2);
    return Vector2{screen_x, screen_y};
}

inline Rectangle screen_to_tile(Rectangle screen_pos, float tile_width, float tile_height, float screen_width, float screen_height, float camera_x,float camera_y){
    Vector2 tl = {screen_pos.x, screen_pos.y};
    // use a point just inside the bottom-right to ensure inclusive tile coverage
    Vector2 br = {screen_pos.x + screen_pos.width, screen_pos.y + screen_pos.height};

    Vector2 tile_coord_tl = screen_to_tile(tl, tile_width, tile_height, screen_width, screen_height, camera_x, camera_y);
    Vector2 tile_coord_br = screen_to_tile(br, tile_width, tile_height, screen_width, screen_height, camera_x, camera_y);

    float w = tile_coord_br.x - tile_coord_tl.x + 1.0f;
    float h = tile_coord_br.y - tile_coord_tl.y + 1.0f;

    return Rectangle{tile_coord_tl.x, tile_coord_tl.y, w, h};
}

inline Rectangle tile_to_screen(Rectangle tile_pos, float tile_width, float tile_height, float screen_width, float screen_height, float camera_x,float camera_y){
    Vector2 tl = tile_to_screen(Vector2{tile_pos.x, tile_pos.y}, tile_width, tile_height, screen_width, screen_height, camera_x, camera_y);
    float w = tile_pos.width * tile_width;
    float h = tile_pos.height * tile_height;
    return Rectangle{tl.x, tl.y, w, h};
}