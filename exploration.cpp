#include "exploration.h"

static void StateHash::combine(size_t &h, size_t v)
{
    h ^= v + 0x9e3779b9 + (h << 6) + (h >> 2);
}

size_t StateHash::operator()(const State &state) const
{
    size_t h = 0;
    combine(h, state.cells);
    for (size_t v : state.hand.dices_freq)
    {
        combine(h, v);
    }
    combine(h, state.nb_throws);
    combine(h, state.score_first);
    return h;
}

bool MoveExp::operator<(const MoveExp& other) const
{
    if (val != other.val) return val < other.val;
    return move < other.move;
}

string MoveExp::save_string() const
{
    return to_string(move) + "," + to_string(val);
}

ostream &operator<<(ostream &ost, const MoveExp& move)
{
    ost << "move = " << move.move << ", E = " << move.val;
    return ost;
}

MoveExp find_state_value(State &state, int depth = 0)
{
    if (DEBUG)
    {
        debug_tabs(depth);
        cout << "normal : " << state << endl;
    }

    if (state_memory.count(state) > 0)
    {
        return state_memory[state];
    }
    if (state.is_finished())
    {
        state_memory[state] = MoveExp{0, -1};
        return state_memory[state];
    }
    MoveExp max_value = {0, -1};
    if (state.nb_throws == NB_THROWS)
    {
        Hand hand_save = state.hand;
        for (int cell = 0; cell < NB_CELLS; cell++)
        {
            if (!state.is_cell_filled(cell))
            {
                state.nb_throws = 1;
                int cell_value = COLUMN_LIST[cell](state.hand);
                int bonus_value = 0;
                if (cell < NB_FIRST_COLUMN && state.score_first < FIRST_COLUMN_BONUS_REQUIREMENT && state.score_first + cell_value >= FIRST_COLUMN_BONUS_REQUIREMENT)
                {
                    bonus_value = FIRST_COLUMN_SCORE_BONUS;
                }

                if (DEBUG)
                {
                    debug_tabs(depth);
                    cout << "cell_value " << cell << "; " << cell_value << endl;
                }

                state.fill_cell(cell, cell_value);
                state.reset_hand();

                MoveExp value = find_state_value_probabilistic(state, depth+1);
                max_value = max(max_value, MoveExp{value.val + cell_value + bonus_value, cell});

                if (DEBUG)
                {
                    debug_tabs(depth);
                    cout << "returned value : " << value << endl;
                }

                state.hand = hand_save;
                state.empty_cell(cell, cell_value);
                state.nb_throws = NB_THROWS;
            }
        }
    }
    else
    {
        Hand hand_save = state.hand;
        for (int mask = 0; mask < (1 << NB_DICE); mask++)
        {
            state.nb_throws++;
            state.remove_dice(mask);

            if (DEBUG)
            {
                debug_tabs(depth);
                cout << "current mask = " << mask << endl;
            }

            MoveExp value = find_state_value_probabilistic(state, depth+1);
            max_value = max(max_value, MoveExp{value.val, mask});

            if (DEBUG)
            {
                debug_tabs(depth);
                cout << "mask = " << mask << ", value : " << value << endl;
            }

            state.hand = hand_save;
            state.nb_throws--;
        }
        if (DEBUG)
        {
            debug_tabs(depth);
            cout << "max value after mask : " << max_value << endl;
        }
    }
    state_memory[state] = max_value;
    return max_value;
}

MoveExp find_state_value_probabilistic(State &state, int depth = 0)
{
    if (DEBUG)
    {
        debug_tabs(depth);
        cout << "proba : " << state << endl;
    }

    if (state_memory.count(state) > 0)
    {
        return state_memory[state];
    }
    if (state.is_finished())
    {
        state_memory[state] = MoveExp{0, -1};
        return state_memory[state];
    }
    if (state.hand.dices_freq[DICE_SIZE] == 0)
    {
        MoveExp value = find_state_value(state, depth+1);
        return value;
    }
    double sum = 0;
    for (int dice_val = 0; dice_val < DICE_SIZE; dice_val++)
    {
        state.hand.remove_dice(DICE_SIZE);
        state.hand.add_dice(dice_val);

        MoveExp value = find_state_value_probabilistic(state, depth+1);
        sum += value.val;

        state.hand.remove_dice(dice_val);
        state.hand.add_dice(DICE_SIZE);
    }
    sum /= DICE_SIZE;
    state_memory[state] = MoveExp{sum, -1};
    return state_memory[state];
}