#pragma once
#include <raylib.h>
#include "core/ecs.h"

Entity spawn_archer(Vector2 pos, Mask team);
Entity spawn_knight(Vector2 pos, Mask team);
Entity spawn_horseman(Vector2 pos, Mask team);
Entity spawn_crossbow(Vector2 pos, Mask team);
Entity spawn_pike(Vector2 pos, Mask team);
Entity spawn_grid(Vector2 pos);
