#include "state.h"

bool State::operator==(const State &other) const
{
    return cells == other.cells &&
            hand == other.hand &&
            nb_throws == other.nb_throws &&
            ((score_first >= FIRST_COLUMN_BONUS_REQUIREMENT &&
                other.score_first >= FIRST_COLUMN_BONUS_REQUIREMENT) ||
                score_first == other.score_first) &&
            can_yahtzee_bonus == other.can_yahtzee_bonus;
}

bool State::operator<(const State &other) const
{
    if (cells != other.cells) return cells < other.cells;
    if (nb_throws != other.nb_throws) return nb_throws < other.nb_throws;
    if (!(hand == other.hand)) return hand < other.hand;
    if (score_first <= FIRST_COLUMN_BONUS_REQUIREMENT && other.score_first <= FIRST_COLUMN_BONUS_REQUIREMENT
        && score_first != other.score_first) return score_first < other.score_first;
    if (can_yahtzee_bonus != other.can_yahtzee_bonus) return can_yahtzee_bonus < other.can_yahtzee_bonus;
    return score_second < other.score_second;
}

bool State::is_finished() const
{
    return cells == (1 << NB_CELLS) - 1;
}

bool State::is_probabilistic_state() const
{
    return hand.dices_freq[DICE_SIZE] > 0 && !is_finished();
}

int State::value() const
{
    int v = score_first + score_second;
    if (score_first >= FIRST_COLUMN_BONUS_REQUIREMENT)
    {
        v += FIRST_COLUMN_SCORE_BONUS;
    }
    return v;
}

bool State::is_cell_filled(int n) const
{
    return (cells >> n) & 1;
}

int State::nb_cells_filled() const
{
    int cpt = 0;
    for (int i = 0; i < NB_CELLS; i++)
    {
        cpt += is_cell_filled(i);
    }
    return cpt;
}

void State::fill_cell(int n, int v)
{
    cells |= (1 << n);
    if (n < NB_FIRST_COLUMN) score_first += v;
    else score_second += v;
}

void State::empty_cell(int n, int v)
{
    cells &= ~(1 << n);
    if (n < NB_FIRST_COLUMN) score_first -= v;
    else score_second -= v;
}

void State::reset_hand()
{
    for (int v : hand.get_list())
    {
        hand.remove_dice(v);
        hand.add_dice(DICE_SIZE);
    }
}

void State::remove_dice(int mask)
{
    vector<int> list = hand.get_list();
    for (int i = 0; i < NB_DICE; i++)
    {
        if ((mask >> i) & 1)
        {
            hand.remove_dice(list[i]);
            hand.add_dice(DICE_SIZE);
        }
    }
}

string State::save_string() const
{
    return to_string(cells) + "," + hand.save_string() + "," + to_string(nb_throws) + "," + to_string(score_first);
}

ostream &operator<<(ostream &ost, const State &state)
{
    ost << "(cells = " << bitset<NB_CELLS>(state.cells) << ", hand = " << state.hand << ", throw = "
        << state.nb_throws << ", score = " << state.score_first << "/" << state.score_second
        << ", yahtzee_bonus = " << state.can_yahtzee_bonus << ")";
    return ost;
}

void StateHash::combine(size_t &h, size_t v)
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
    combine(h, min(state.score_first, FIRST_COLUMN_BONUS_REQUIREMENT));
    combine(h, state.can_yahtzee_bonus);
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