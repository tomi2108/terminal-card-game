#pragma once

#include <raylib.h>

typedef enum { ICON_SHIELD } Icon;

void icons_init(void);
void icons_destroy(void);
Texture2D *icon_get(Icon icon);
