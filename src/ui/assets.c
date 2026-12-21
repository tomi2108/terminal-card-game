#include "src/ui/assets.h"
#include "src/ui/element.h"
#include "src/ui/fonts.h"
#include "src/ui/icons.h"
#include "src/ui/sprites.h"
#include "src/ui/status.h"

void asset_manager_init(void) {
  element_icons_init();
  status_icons_init();
  icons_init();
  fonts_init();
  sprites_init();
}

void asset_manager_destroy(void) {
  element_icons_destroy();
  status_icons_destroy();
  icons_destroy();
  fonts_destroy();
  sprites_destroy();
}
