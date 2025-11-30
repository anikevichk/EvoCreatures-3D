//
// Created by mivashch on 11/30/25.
//

#include "WaterObject.h"
#include <raylib.h>

void WaterObject::createObject() {
    body = nullptr;
}

float WaterObject::surfaceY() const  {
        return drawPosition_.value().y + halfExtents.y;
}

void WaterObject::draw() {
    BeginBlendMode(BLEND_ALPHA);

    DrawCube(
        {startPos.x, startPos.y, startPos.z},
        halfExtents.x * 2.0f,
        halfExtents.y * 2.0f,
        halfExtents.z * 2.0f,
        color
    );

    EndBlendMode();
}
