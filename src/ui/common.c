#include "common.h"
#include <string.h>

void draw_wrapped_text(GameFont font_type, const char *text, Vector2 position,
                       float max_width, float font_size, float spacing,
                       Color color) {
  Font *font = font_get(font_type);

  char line[512] = {0};
  int line_length = 0;

  const char *word = text;

  while (*word) {
    while (*word == ' ')
      word++;

    if (!*word)
      break;

    const char *end = word;
    while (*end && *end != ' ')
      end++;

    int word_length = (int)(end - word);

    if (word_length >= (int)sizeof(line))
      break;

    char candidate[512];
    int candidate_length = line_length;

    if (candidate_length > 0)
      candidate[candidate_length++] = ' ';

    memcpy(candidate + candidate_length, word, word_length);
    candidate_length += word_length;
    candidate[candidate_length] = '\0';

    if (line_length > 0 &&
        MeasureTextEx(*font, candidate, font_size, spacing).x > max_width) {
      DrawTextEx(*font, line, position, font_size, spacing, color);

      position.y += font_size + 6 * (font_size / 30.0f);

      line_length = 0;
      line[0] = '\0';
      continue;
    }

    memcpy(line, candidate, candidate_length + 1);
    line_length = candidate_length;

    word = end;
  }

  if (line_length > 0)
    DrawTextEx(*font, line, position, font_size, spacing, color);
}
