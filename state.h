#pragma once
#include <iostream>
#include <bitset>
#include "hand.h"
#include "constant.h"

struct State
{
    int cells = 0;
    Hand hand;
    int nb_throws = 1;
    int score_first = 0; // first column
    int score_second = 0;
    bool can_yahtzee_bonus = true; // true if the 100 point yahtzee bonus is still possible

    bool operator==(const State &other) const;
    bool operator<(const State &other) const;

    bool is_finished() const;
    bool is_probabilistic_state() const;
    int value() const;
    bool is_cell_filled(int n) const;

    int nb_cells_filled() const;

    void fill_cell(int n, int v);
    void empty_cell(int n, int v);
    void reset_hand();
    void remove_dice(int mask);

    string save_string() const;
};

ostream &operator<<(ostream &ost, const State &state);

struct StateHash
{
    static void combine(size_t &h, size_t v);
    size_t operator()(const State &state) const;
};

struct MoveExp
{
    double val;
    int move; // -1 for no move, cell number for cell selection, mask for dice selection

    bool operator<(const MoveExp& other) const;
    string save_string() const;
};

ostream &operator<<(ostream &ost, const MoveExp& move);
