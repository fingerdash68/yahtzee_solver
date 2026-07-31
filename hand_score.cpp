#include "hand_score.h"

int score_one(const Hand& hand) { return 1*hand.dices_freq[0]; }
int score_two(const Hand& hand) { return 2*hand.dices_freq[1]; }
int score_three(const Hand& hand) { return 3*hand.dices_freq[2]; }
int score_four(const Hand& hand) { return 4*hand.dices_freq[3]; }
int score_five(const Hand& hand) { return 5*hand.dices_freq[4]; }
int score_six(const Hand& hand) { return 6*hand.dices_freq[5]; }

int score_three_of_a_kind(const Hand& hand)
{
    int S = 0;
    bool three = false;
    for (int i = 0; i < DICE_SIZE; i++)
    {
        if (hand.dices_freq[i] >= 3) three = true;
        S += hand.dices_freq[i] * (i+1);
    }
    if (three) return S;
    return 0;
}

int score_four_of_a_kind(const Hand& hand)
{
    int S = 0;
    bool four = false;
    for (int i = 0; i < DICE_SIZE; i++)
    {
        if (hand.dices_freq[i] >= 4) four = true;
        S += hand.dices_freq[i] * (i+1);
    }
    if (four) return S;
    return 0;
}

int score_full_house(const Hand& hand)
{
    int cpt_two = 0, cpt_three = 0;
    for (int i = 0; i < DICE_SIZE; i++)
    {
        if (hand.dices_freq[i] >= 2) cpt_two++;
        if (hand.dices_freq[i] >= 3) cpt_three++;
    }
    if (cpt_two >= 2 && cpt_three >= 1) return SCORE_FULL_HOUSE;
    return 0;
}

int score_small_straight(const Hand& hand)
{
    int run = 0;
    for (int i = 0; i < DICE_SIZE; i++)
    {
        if (hand.dices_freq[i] >= 0) run++;
        else run = 0;
        if (run >= 4) return SCORE_SMALL_STRAIGHT;
    }
    return 0;
}

int score_big_straight(const Hand& hand)
{
    int run = 0;
    for (int i = 0; i < DICE_SIZE; i++)
    {
        if (hand.dices_freq[i] >= 0) run++;
        else run = 0;
        if (run >= 5) return SCORE_BIG_STRAIGHT;
    }
    return 0;
}

int score_five_of_a_kind(const Hand& hand)
{
    for (int i = 0; i < DICE_SIZE; i++)
    {
        if (hand.dices_freq[i] >= 5)
        {
            return SCORE_FIVE_OF_A_KIND;
        }
    }
    return 0;
}

int score_chance(const Hand& hand)
{
    int S = 0;
    for (int i = 0; i < DICE_SIZE; i++)
    {
        S += hand.dices_freq[i] * (i+1);
    }
    return S;
}