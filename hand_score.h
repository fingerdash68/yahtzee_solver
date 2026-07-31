#pragma once
#include "hand.h"

struct Hand;

int score_one(const Hand&);
int score_two(const Hand&);
int score_three(const Hand&);
int score_four(const Hand&);
int score_five(const Hand&);
int score_six(const Hand&);
int score_three_of_a_kind(const Hand&);
int score_four_of_a_kind(const Hand&);
int score_full_house(const Hand&);
int score_small_straight(const Hand&);
int score_big_straight(const Hand&);
int score_five_of_a_kind(const Hand&);
int score_chance(const Hand&);