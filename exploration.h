#pragma once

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

MoveExp find_state_value(State &state, int depth = 0);
MoveExp find_state_value_probabilistic(State &state, int depth = 0);