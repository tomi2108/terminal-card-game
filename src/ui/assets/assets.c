#include "src/ui/assets/assets.h"
#include "src/ui/assets/element.h"
#include "src/ui/assets/fonts.h"
#include "src/ui/assets/icons.h"
#include "src/ui/assets/sprites.h"
#include "src/ui/assets/status.h"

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
