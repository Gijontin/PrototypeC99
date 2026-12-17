#include <stdio.h>
#include "dev_Tools.h"

Circle dt_TransformToCircle(World *world, int id){

    if ((world->masks[id] & COMP_TRANSFORM) != COMP_TRANSFORM) {printf("dt_TransformToCircle id:%d failed", id); return (Circle){(Vector2){0, 0}, 0};}

    return (Circle){
        .center.x = world->transforms[id].position.x + (world->transforms[id].size.x * 0.5f),
        .center.y = world->transforms[id].position.y - (world->transforms[id].size.y * 0.5f),
        .radiusSize = (world->transforms[id].size.x * 0.5f),
    };
}

void dt_DrawCircle(Circle c, Color color) {
    DrawCircleV(c.center, c.radiusSize, color);
    DrawCircleLinesV(c.center, c.radiusSize, RAYWHITE);
}