#include "ui.h"
#include "card.h"
#include "combat.h"
#include "entity.h"

#include <ncurses.h>
#include <stdio.h>
#include <string.h>

#define MAX_CARD_COLUMNS 4

#define COLOR_DEFAULT 1
#define COLOR_PANEL 2
#define COLOR_SELECTED 3
#define COLOR_MUTED 4
#define COLOR_HEALTH 5
#define COLOR_ENERGY 6
#define COLOR_ENEMY 7

typedef enum { UI_SELECT_CARD, UI_SELECT_TARGET } UIState;

static UIState ui_state = UI_SELECT_CARD;

static int selected_card = 0;
static int selected_enemy = 0;
static int pending_card = -1;

static int card_count = 0;

static char *target_type_name(Card *card) {
  for (int i = 0; i < arr_len(card->effects); i++) {
    if (card->effects[i].target_type == TARGET_ALL_ENEMIES)
      return "All";
  }

  for (int i = 0; i < arr_len(card->effects); i++) {
    if (card->effects[i].target_type == TARGET_SELF)
      return "Self";
  }

  return "";
}

static char *element_name(Element element) {
  switch (element) {
  case ELEMENT_FIRE:
    return "Fire";
  case ELEMENT_WATER:
    return "Water";
  case ELEMENT_ICE:
    return "Ice";
  case ELEMENT_ELECTRIC:
    return "Electric";
  case ELEMENT_GRASS:
    return "Grass";
  case ELEMENT_EARTH:
    return "Earth";
  case ELEMENT_WIND:
    return "Wind";
  default:
    return "";
  }
}

static const char *status_name(StatusType type) {
  switch (type) {
  case STATUS_BURN:
    return "Burn";
  case STATUS_POISON:
    return "Poison";
  case STATUS_REGENERATION:
    return "Regen";
  case STATUS_FREEZE:
    return "Freeze";
  case STATUS_STUNNED:
    return "Stun";
  case STATUS_STAGGER:
    return "Stagger";
  case STATUS_EXPOSED:
    return "Exposed";
  default:
    return "Unknown";
  }
}

static void init_colors(void) {
  if (!has_colors())
    return;

  start_color();
  use_default_colors();

  init_pair(COLOR_DEFAULT, COLOR_WHITE, -1);
  init_pair(COLOR_PANEL, COLOR_CYAN, -1);
  init_pair(COLOR_SELECTED, COLOR_BLACK, COLOR_WHITE);
  init_pair(COLOR_MUTED, COLOR_WHITE, -1);
  init_pair(COLOR_HEALTH, COLOR_GREEN, -1);
  init_pair(COLOR_ENERGY, COLOR_YELLOW, -1);
  init_pair(COLOR_ENEMY, COLOR_RED, -1);
}

void ui_init(void) {
  initscr();
  cbreak();
  noecho();
  keypad(stdscr, TRUE);
  curs_set(0);

  set_escdelay(25);
  init_colors();

  timeout(100);
}

void ui_close(void) { endwin(); }

static void draw_panel(int y, int x, int height, int width, char *title) {
  if (height < 2 || width < 2)
    return;

  attron(COLOR_PAIR(COLOR_PANEL));

  mvaddch(y, x, ACS_ULCORNER);
  mvhline(y, x + 1, ACS_HLINE, width - 2);
  mvaddch(y, x + width - 1, ACS_URCORNER);

  for (int i = 1; i < height - 1; i++) {
    mvaddch(y + i, x, ACS_VLINE);
    mvaddch(y + i, x + width - 1, ACS_VLINE);
  }

  mvaddch(y + height - 1, x, ACS_LLCORNER);
  mvhline(y + height - 1, x + 1, ACS_HLINE, width - 2);
  mvaddch(y + height - 1, x + width - 1, ACS_LRCORNER);

  attron(A_BOLD);
  mvprintw(y, x + 2, " %s ", title);
  attroff(A_BOLD);

  attroff(COLOR_PAIR(COLOR_PANEL));
}

static void draw_hp_bar(int y, int x, int width, int hp, int max_hp) {
  if (max_hp <= 0)
    max_hp = 1;
  if (hp < 0)
    hp = 0;
  if (hp > max_hp)
    hp = max_hp;
  if (width <= 0)
    return;
  int filled = (hp * width) / max_hp;
  attron(COLOR_PAIR(COLOR_HEALTH));
  for (int i = 0; i < filled; i++)
    mvaddch(y, x + i, ACS_CKBOARD);
  attroff(COLOR_PAIR(COLOR_HEALTH));
  attron(COLOR_PAIR(COLOR_MUTED));
  for (int i = filled; i < width; i++)
    mvaddch(y, x + i, ACS_CKBOARD);
  mvprintw(y + 1, x, "%d/%d", hp, max_hp);
  attroff(COLOR_PAIR(COLOR_MUTED));
}

static int next_alive_enemy(Combat *combat, int current, int direction) {
  int count = arr_len(combat->enemies);
  for (int i = 0; i < count; i++) {
    current = (current + direction + count) % count;
    if (entity_is_alive(&combat->enemies[current].entity))
      return current;
  }
  return -1;
}

static void draw_statuses(Entity *entity, int y, int x, int max_width) {
  int col = 0;

  if (!entity->statuses || arr_len(entity->statuses) == 0) {
    mvprintw(y, x + col, "");
    return;
  }

  for (int i = 0; i < arr_len(entity->statuses); i++) {
    StatusEffect *status = &entity->statuses[i];

    char buffer[64];
    snprintf(buffer, sizeof(buffer), "%s %d", status_name(status->type),
             status->stacks);

    int len = strlen(buffer);
    int separator = (i > 0) ? 3 : 0;

    if (col + separator + len > max_width)
      break;

    if (separator) {
      mvprintw(y, x + col, " | ");
      col += separator;
    }

    mvprintw(y, x + col, "%s", buffer);
    col += len;
  }
}

static void draw_player(Player *player) {
  int width = COLS - 2;

  draw_panel(1, 1, 7, width, "PLAYER");

  mvprintw(2, 3, "%s", player->entity.name ? player->entity.name : "Unknown");

  mvprintw(4, 3, "HP");

  draw_hp_bar(4, 7, 20, player->entity.hp, player->entity.max_hp);

  attron(COLOR_PAIR(COLOR_ENERGY) | A_BOLD);
  mvprintw(4, 35, "ENERGY");
  mvprintw(5, 35, "%d / %d", player->energy, player->max_energy);
  attroff(COLOR_PAIR(COLOR_ENERGY) | A_BOLD);

  mvprintw(4, 55, "BLOCK");
  mvprintw(5, 55, "%d", player->entity.block);
  draw_statuses(&player->entity, 6, 3, width - 4);
}

static void draw_enemy(Enemy *enemy, int index, int y, int x, int width) {
  char title[64];

  bool selected = ui_state == UI_SELECT_TARGET && index == selected_enemy;

  snprintf(title, sizeof(title), "%s %d",
           enemy->entity.name ? enemy->entity.name : "Enemy", index + 1);

  draw_panel(y, x, 8, width, title);

  if (selected) {
    attron(COLOR_PAIR(COLOR_SELECTED) | A_BOLD);
    mvprintw(y, x + 2, " > %s ", title);
    attroff(COLOR_PAIR(COLOR_SELECTED) | A_BOLD);
  }

  if (!entity_is_alive(&enemy->entity)) {
    attron(COLOR_PAIR(COLOR_MUTED) | A_BOLD);
    mvprintw(y + 2, x + 2, "DEFEATED");
    attroff(COLOR_PAIR(COLOR_MUTED) | A_BOLD);
    return;
  }

  mvprintw(y + 2, x + 2, "HP");

  draw_hp_bar(y + 2, x + 7, width - 12, enemy->entity.hp, enemy->entity.max_hp);

  mvprintw(y + 4, x + 2, "Block: %d", enemy->entity.block);

  mvprintw(y + 5, x + 2, "Intent: %s",
           enemy->intent == -1
               ? "Passing"
               : enemy->definition->attacks[enemy->intent].name);

  draw_statuses(&enemy->entity, y + 6, x + 2, width - 4);
}

static void draw_enemies(Combat *combat) {
  if (arr_len(combat->enemies) <= 0)
    return;

  int columns = arr_len(combat->enemies);

  if (columns > 4)
    columns = 4;

  int gap = 1;
  int available = COLS - 2;
  int width = (available - gap * (columns - 1)) / columns;

  for (int i = 0; i < arr_len(combat->enemies); i++) {
    int col = i % columns;
    int row = i / columns;

    int x = 1 + col * (width + gap);
    int y = 9 + row * 8;

    draw_enemy(&combat->enemies[i], i, y, x, width);
  }
}
static void draw_wrapped_text(int y, int x, int max_width, int max_lines,
                              const char *text) {
  if (!text || max_width <= 0 || max_lines <= 0)
    return;

  int line = 0;
  int col = 0;

  while (*text && line < max_lines) {
    while (*text == ' ')
      text++;

    if (!*text)
      break;
    const char *word = text;
    int word_len = 0;

    while (text[word_len] && text[word_len] != ' ')
      word_len++;
    if (col > 0 && col + 1 + word_len > max_width) {
      line++;
      col = 0;

      if (line >= max_lines)
        break;
    }
    if (col > 0) {
      mvaddch(y + line, x + col, ' ');
      col++;
    }

    int print_len = word_len;
    if (print_len > max_width - col)
      print_len = max_width - col;
    if (print_len > 0) {
      mvaddnstr(y + line, x + col, word, print_len);
      col += print_len;
    }
    text += word_len;
  }
}

static void draw_card(Card *card, int index, int y, int x, int width,
                      int height) {
  bool selected = index == selected_card;

  int color = selected ? COLOR_SELECTED : COLOR_DEFAULT;

  attron(COLOR_PAIR(color) | (selected ? A_BOLD : A_NORMAL));

  mvaddch(y, x, ACS_ULCORNER);
  mvhline(y, x + 1, ACS_HLINE, width - 2);
  mvaddch(y, x + width - 1, ACS_URCORNER);

  for (int row = 1; row < height - 1; row++) {
    mvaddch(y + row, x, ACS_VLINE);
    mvhline(y + row, x + 1, ' ', width - 2);
    mvaddch(y + row, x + width - 1, ACS_VLINE);
  }

  mvaddch(y + height - 1, x, ACS_LLCORNER);
  mvhline(y + height - 1, x + 1, ACS_HLINE, width - 2);
  mvaddch(y + height - 1, x + width - 1, ACS_LRCORNER);

  mvprintw(y + 1, x + 2, "[%d]", index + 1);

  mvprintw(y + 1, x + width - 12, "%d ENERGY", card->cost);
  mvprintw(y + 2, x + width - 12, "%s", target_type_name(card));

  mvprintw(y + 2, x + 2, "%.*s", width - 5,
           card->name ? card->name : "Unknown");

  mvprintw(y + 3, x + 2, "%s", element_name(card->element));

  mvhline(y + 4, x + 2, ACS_HLINE, width - 4);

  draw_wrapped_text(y + 5, x + 2, width - 4, height - 6, card->description);
  attroff(COLOR_PAIR(color) | (selected ? A_BOLD : A_NORMAL));
}

static void draw_hand(Player *player) {
  int count = arr_len(player->hand);

  card_count = count;

  if (count <= 0) {
    mvprintw(LINES - 5, 2, "No cards in hand");
    return;
  }

  int columns = count;

  if (columns > MAX_CARD_COLUMNS)
    columns = MAX_CARD_COLUMNS;

  int rows = (count + columns - 1) / columns;

  int gap = 1;
  int margin = 1;

  int available = COLS - margin * 2;
  int width = (available - gap * (columns - 1)) / columns;

  int height = 9;

  int start_y = LINES - (rows * height + (rows - 1) * gap) - 2;

  mvprintw(start_y - 1, 2, "YOUR HAND");

  for (int i = 0; i < count && i < MAX_CARDS; i++) {
    int col = i % columns;
    int row = i / columns;

    int x = margin + col * (width + gap);
    int y = start_y + row * (height + gap);

    draw_card(&player->hand[i], i, y, x, width, height);
  }
}

static void draw_phase(Combat *combat) {
  char *phase = "UNKNOWN";

  switch (combat->phase) {
  case TURN_PLAYER:
    phase = "YOUR TURN";
    break;
  case TURN_ENEMIES:
    phase = "ENEMY TURN";
    break;
  case TURN_VICTORY:
    phase = "VICTORY";
    break;
  case TURN_DEFEAT:
    phase = "DEFEAT";
    break;
  }

  attron(A_BOLD);
  mvprintw(0, COLS - (int)strlen(phase) - 2, "%s", phase);
  attroff(A_BOLD);
}

void ui_draw(Player *player, Combat *combat) {
  if (!player || !combat)
    return;

  erase();

  if (LINES < 24 || COLS < 60) {
    mvprintw(0, 0, "Terminal too small. Need at least 60x24.");
    wnoutrefresh(stdscr);
    doupdate();
    return;
  }

  draw_phase(combat);
  draw_player(player);
  draw_enemies(combat);

  if (player->hand && arr_len(player->hand) > 0)
    draw_hand(player);

  if (ui_state == UI_SELECT_TARGET) {
    mvprintw(LINES - 1, 2,
             "[Left/Right] Select Target  [Enter] Confirm  [Esc] Cancel");
  } else {
    mvprintw(LINES - 1, 2,
             "[Arrows] Select Card  [Enter] Play  [1-9] Play  [Space] End Turn "
             " [Q] Quit");
  }

  wnoutrefresh(stdscr);
  doupdate();
}

CombatAction ui_get_action(Player *player, Combat *combat) {
  if (!player || !combat)
    return (CombatAction){0};

  card_count = arr_len(player->hand);

  if (card_count <= 0) {
    selected_card = 0;
    ui_state = UI_SELECT_CARD;
    pending_card = -1;
  } else if (selected_card >= card_count) {
    selected_card = card_count - 1;
  }

  int key = getch();

  // TARGET SELECTION
  if (ui_state == UI_SELECT_TARGET) {
    switch (key) {
    case KEY_LEFT:
      selected_enemy = next_alive_enemy(combat, selected_enemy, -1);
      break;

    case KEY_RIGHT:
      selected_enemy = next_alive_enemy(combat, selected_enemy, 1);
      break;

    case '\n':
    case KEY_ENTER:
      if (pending_card >= 0 && pending_card < card_count) {

        CombatAction action = {.type = COMBAT_ACTION_PLAY_CARD,
                               .card_index = pending_card,
                               .target_index = selected_enemy};

        ui_state = UI_SELECT_CARD;
        pending_card = -1;

        return action;
      }
      break;

    case 27: // ESC
      ui_state = UI_SELECT_CARD;
      pending_card = -1;
      break;
    }

    return (CombatAction){0};
  }

  // CARD SELECTION
  switch (key) {
  case KEY_LEFT:
    if (selected_card > 0)
      selected_card--;
    break;

  case KEY_RIGHT:
    if (selected_card < card_count - 1)
      selected_card++;
    break;

  case KEY_UP:
    if (selected_card >= MAX_CARD_COLUMNS)
      selected_card -= MAX_CARD_COLUMNS;
    break;

  case KEY_DOWN:
    if (selected_card + MAX_CARD_COLUMNS < card_count)
      selected_card += MAX_CARD_COLUMNS;
    break;

  case '\n':
  case KEY_ENTER: {
    if (selected_card < 0 || selected_card >= card_count)
      break;

    Card *card = &player->hand[selected_card];

    if (card_requires_target(card) && combat_alive_enemies(combat) > 1) {
      pending_card = selected_card;
      selected_enemy = next_alive_enemy(combat, -1, 1);
      ui_state = UI_SELECT_TARGET;
      break;
    }

    return (CombatAction){.type = COMBAT_ACTION_PLAY_CARD,
                          .card_index = selected_card,
                          .target_index = next_alive_enemy(combat, -1, 1)};
  }

  case ' ':
    return (CombatAction){.type = COMBAT_ACTION_END_TURN};

  case 'q':
  case 'Q':
    return (CombatAction){.type = 0};

  default:
    if (key >= '1' && key <= '9') {
      int index = key - '1';

      if (index >= card_count)
        break;

      selected_card = index;

      Card *card = &player->hand[index];

      if (card_requires_target(card)) {
        if (combat_alive_enemies(combat) <= 0)
          break;

        pending_card = index;
        selected_enemy = next_alive_enemy(combat, -1, 1);
        ui_state = UI_SELECT_TARGET;

        break;
      }

      return (CombatAction){.type = COMBAT_ACTION_PLAY_CARD,
                            .card_index = index,
                            .target_index = next_alive_enemy(combat, -1, 1)};
    }

    break;
  }

  return (CombatAction){0};
}
