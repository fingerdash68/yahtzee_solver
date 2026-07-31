#pragma once

struct State
{
    int cells = 0;
    Hand hand;
    int nb_throws = 1;
    int score_first = 0; // first column
    int score_second = 0;

    bool operator==(const State &other) const;
    bool operator<(const State &other) const;

    bool is_finished() const;
    bool is_probabilistic_state() const;
    int value() const;
    bool is_cell_filled(int n) const;

    void fill_cell(int n, int v);
    void empty_cell(int n, int v);
    void reset_hand();
    void remove_dice(int mask);

    string save_string() const;
};

ostream &operator<<(ostream &ost, const State &state);