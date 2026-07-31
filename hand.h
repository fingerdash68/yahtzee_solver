#pragma once
#include "constant.h"

struct Hand
{
    vector<int> dices_freq = vector<int>(DICE_SIZE+1, 0);

    Hand();
    Hand(initializer_list<int> values);
    Hand(int n, int v = 0);

    void add_dice(int nb);
    bool remove_dice(int nb);

    bool operator==(const Hand &other) const;
    bool operator<(const Hand &other) const;

    vector<int> get_list() const;
    string save_string() const;
};

ostream &operator<<(ostream &ost, const Hand &hand);