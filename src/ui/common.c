#include "common.h"
#include <string.h>

void draw_wrapped_text(const char *text, Vector2 position, float max_width,
                       float font_size, float spacing, Color color) {
  const char *start = text;
  const char *word = text;
  char line[512];
  int line_length = 0;

  while (*word) {
    while (*word == ' ')
      word++;

    const char *end = word;
    while (*end && *end != ' ')
      end++;

    int word_length = (int)(end - word);

    if (line_length + word_length + 1 >= sizeof(line))
      break;

    memcpy(line + line_length, word, word_length);
    line_length += word_length;
    line[line_length] = '\0';

    if (MeasureTextEx(GetFontDefault(), line, font_size, spacing).x >
        max_width) {
      line[line_length - word_length] = '\0';
      DrawTextEx(GetFontDefault(), line, position, font_size, spacing, color);

      position.y += font_size + 6;
      line_length = 0;
      start = word;
    }

    if (line_length > 0 && word != start) {
      line[line_length++] = ' ';
      line[line_length] = '\0';
    }

    word = *end ? end + 1 : end;
  }

  if (line_length > 0)
    DrawTextEx(GetFontDefault(), line, position, font_size, spacing, color);
}
