#include "deck.h"

void deck_reset(Deck *deck) {
  deck->top = deck->count - 1;
  deck_shuffle(deck);
}

Card deck_draw(Deck *deck) {
  Card card = deck->cards[deck->top];
  deck->cards[deck->top] = (Card){0};
  deck->top--;
  return card;
}

void deck_shuffle(Deck *deck) {
  for (int i = deck->top; i > 0; i--) {
    int j = rand() % (i + 1);
    Card temp = deck->cards[i];
    deck->cards[i] = deck->cards[j];
    deck->cards[j] = temp;
  }
}

bool deck_is_empty(Deck *deck) { return !deck || deck->top < 0; }

void deck_recycle(Deck *deck, Card *discard, int *discard_count) {
  deck->top = 0;
  for (int i = 0; i < *discard_count; i++) {
    deck->cards[deck->top++] = discard[i];
    discard[i] = (Card){0};
  }

  *discard_count = 0;
  deck_reset(deck);
}

void deck_destroy(Deck *deck) {
  if (!deck)
    return;

  for (int i = 0; i < deck->count; i++)
    card_destroy(&deck->cards[i]);

  free(deck->cards);
  *deck = (Deck){0};
}

Deck deck_get_starter(Element element) {
  Deck deck = {0};

  Card *cards = data_manager_get_cards();
  int count = data_manager_get_cards_count();

  deck.cards = calloc(DECK_LENGTH, sizeof(Card));

  for (int i = 0; i < count && deck.count < DECK_LENGTH; i++) {
    if (cards[i].element != element || !cards[i].starter)
      continue;

    if (!card_clone(&cards[i], &deck.cards[deck.count]))
      continue;

    deck.count++;
  }

  deck.top = deck.count - 1;
  return deck;
}
