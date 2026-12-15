#include "deck.h"

void deck_reset(Deck *deck) {
  if (!deck || !deck->cards || deck->count <= 0)
    return;

  deck->top = deck->count - 1;
  deck_shuffle(deck);
}

Card deck_draw(Deck *deck) {
  if (deck_is_empty(deck))
    return (Card){0};

  return deck->cards[deck->top--];
}

void deck_shuffle(Deck *deck) {
  if (!deck || !deck->cards || deck->count <= 1)
    return;

  for (int i = deck->count - 1; i > 0; i--) {
    int j = rand() % (i + 1);

    Card temp = deck->cards[i];
    deck->cards[i] = deck->cards[j];
    deck->cards[j] = temp;
  }
}

bool deck_is_empty(Deck *deck) { return !deck || deck->top < 0; }

Deck deck_get_starter(Element element) {
  Deck deck = {0};
  Card *cards = data_manager_get_cards();
  printf("CARD: %s", cards[0].name);
  fflush(stdout);
  int count = data_manager_get_cards_count();
  deck.cards = calloc(DECK_LENGTH, sizeof(Card));

  if (!deck.cards)
    return deck;

  for (int i = 0; i < count && deck.count < DECK_LENGTH; i++) {
    if (cards[i].element != element || !cards[i].starter)
      continue;
    printf("name=%s effects=%d ptr=%p\n", cards[i].name, cards[i].effect_count,
           (void *)cards[i].effects);
    printf("Cloning: %s\n", cards[i].name);
    if (!card_clone(&cards[i], &deck.cards[deck.count]))
      continue;
    printf("Cloned: %s\n", deck.cards[deck.count].name);
    deck.count++;
  }

  deck.top = deck.count - 1;
  return deck;
}

void deck_destroy(Deck *deck) {
  if (!deck)
    return;

  for (int i = 0; i < deck->count; i++)
    card_destroy(&deck->cards[i]);

  free(deck->cards);
  *deck = (Deck){0};
}
