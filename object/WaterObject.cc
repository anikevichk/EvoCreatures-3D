//
// Created by mivashch on 11/30/25.
//

#include "WaterObject.h"
#include <raylib.h>

void WaterObject::createObject() {
    body_ = nullptr;
}

void WaterObject::draw() {
    BeginBlendMode(BLEND_ALPHA);

    DrawCube(
        {startPos_.x, startPos_.y, startPos_.z},
        halfExtents_.x * 2.0f,
        halfExtents_.y * 2.0f,
        halfExtents_.z * 2.0f,
        color_
    );

    EndBlendMode();
}
