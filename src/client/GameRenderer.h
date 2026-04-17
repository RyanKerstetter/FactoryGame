#pragma once

#include "ryanUI/UI.h"
#include "ClientWorldManager.h"


class GameRenderer : public ryanUI::Component {
public:
    ClientWorldManager& wm;
    Vector2& camera;

    GameRenderer(Vector2 size,Vector2& camera,ClientWorldManager& wm);

    void render(Vector2 position, float opacity) override;
};