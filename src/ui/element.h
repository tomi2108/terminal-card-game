#pragma once

#include "src/element.h"
#include <raylib.h>

Texture2D *element_get_icon(Element element);
void element_icon_draw(Element element, Vector2 position, float scale);
void element_icons_init(void);
void element_icons_destroy(void);
