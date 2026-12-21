#pragma once

#include "src/status.h"
#include <raylib.h>

Texture2D *status_get_icon(StatusType status);
void status_icon_draw(StatusType status, Vector2 position, float scale);
void status_icons_init(void);
void status_icons_destroy(void);
