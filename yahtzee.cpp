#include <bits/stdc++.h>
#include <fstream>
#include <chrono>
#define DEBUG false
using namespace std;
using namespace std::chrono;

struct Hand;
using ScoreFunc = int(*)(const Hand&);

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

const int DICE_SIZE = 6;
const int NB_DICE = 3;
const int NB_THROWS = 3;
const vector<ScoreFunc> COLUMN_LIST = {score_one, score_two, score_three, score_four, score_five, score_six};
// const vector<ScoreFunc> COLUMN_LIST = {score_three_of_a_kind, score_four_of_a_kind, score_full_house, score_small_straight, score_big_straight, score_five_of_a_kind, score_chance};
// const vector<ScoreFunc> COLUMN_LIST = {score_one, score_two};
const int NB_FIRST_COLUMN = 6;
const int NB_SECOND_COLUMN = 0;
const int NB_CELLS = NB_FIRST_COLUMN + NB_SECOND_COLUMN;

const int SCORE_FULL_HOUSE = 25;
const int SCORE_SMALL_STRAIGHT = 30;
const int SCORE_BIG_STRAIGHT = 40;
const int SCORE_FIVE_OF_A_KIND = 50;
const int FIRST_COLUMN_BONUS_REQUIREMENT = 63;
const int FIRST_COLUMN_SCORE_BONUS = 35;

const string SAVE_FILE = "yahtzee.txt";

long long int get_ms()
{
    return duration_cast<milliseconds>(system_clock::now().time_since_epoch()).count();
}

template <typename T>
ostream& operator<<(ostream &ost, const vector<T> &tab)
{
    for (T v : tab) ost << v << " ";
    return ost;
}

template <typename T>
bool operator==(const vector<T> &A, const vector<T> &B)
{
    if (A.size() != B.size()) return false;
    for (int i = 0; i < A.size(); i++)
    {
        if (A[i] != B[i]) return false;
    }
    return true;
}

template <typename T>
bool operator<(const vector<T> &A, const vector<T> &B)
{
    for (int i = 0; i < min(A.size(), B.size()); i++)
    {
        if (A[i] != B[i]) return A[i] < B[i];
    }
    return A.size() < B.size();
}

struct Hand
{
    vector<int> dices_freq = vector<int>(DICE_SIZE+1, 0);

    Hand()
    {}

    Hand(initializer_list<int> values)
    {
        for (int v : values)
        {
            add_dice(v);
        }
    }

    Hand(int n, int v = 0)
    {
        for (int i = 0; i < n; i++)
        {
            add_dice(v);
        }
    }

    void add_dice(int nb)
    {
        dices_freq[nb]++;
    }

    bool remove_dice(int nb)
    {
        bool ans = dices_freq[nb];
        if (ans) dices_freq[nb]--;
        return ans;
    }

    bool operator==(const Hand &other) const
    {
        return dices_freq == other.dices_freq;
    }

    bool operator<(const Hand &other) const
    {
        return get_list() < other.get_list();
    }

    vector<int> get_list() const
    {
        vector<int> dice;
        for (int v = 0; v < DICE_SIZE+1; v++)
        {
            for (int cpt = 0; cpt < dices_freq[v]; cpt++)
            {
                dice.push_back(v);
            }
        }
        return dice;
    }

    string save_string() const
    {
        string ans = "(";
        bool first = true;
        for (int v : get_list())
        {
            if (first) first = false;
            else ans += ",";
            if (v == DICE_SIZE) ans += "?";
            else ans += to_string(v+1);
        }
        ans += ")";
        return ans;
    }
};

ostream &operator<<(ostream &ost, const Hand &hand)
{
    ost << "(";
    bool first = true;
    for (int v : hand.get_list())
    {
        if (first) first = false;
        else ost << ", ";
        if (v == DICE_SIZE) ost << "?";
        else ost << v+1;
    }
    ost << ")";
    return ost;
}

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

struct State
{
    int cells = 0;
    Hand hand;
    int nb_throws = 1;
    int score_first = 0; // first column
    int score_second = 0;

    bool operator==(const State &other) const
    {
        return cells == other.cells &&
                hand == other.hand &&
                nb_throws == other.nb_throws &&
                score_first == other.score_first;
    }

    bool operator<(const State &other) const
    {
        if (cells != other.cells) return cells < other.cells;
        if (nb_throws != other.nb_throws) return nb_throws < other.nb_throws;
        if (!(hand == other.hand)) return hand < other.hand;
        if (score_first != other.score_first) return score_first < other.score_first;
        return score_second < other.score_second;
    }

    bool is_finished() const
    {
        return cells == (1 << NB_CELLS) - 1;
    }

    bool is_probabilistic_state() const
    {
        return hand.dices_freq[DICE_SIZE] > 0 && !is_finished();
    }

    int value() const
    {
        int v = score_first + score_second;
        if (score_first >= FIRST_COLUMN_BONUS_REQUIREMENT)
        {
            v += FIRST_COLUMN_SCORE_BONUS;
        }
        return v;
    }

    bool is_cell_filled(int n) const
    {
        return (cells >> n) & 1;
    }

    void fill_cell(int n, int v)
    {
        cells |= (1 << n);
        if (n < NB_FIRST_COLUMN) score_first += v;
        else score_second += v;
    }

    void empty_cell(int n, int v)
    {
        cells &= ~(1 << n);
        if (n < NB_FIRST_COLUMN) score_first -= v;
        else score_second -= v;
    }

    void reset_hand()
    {
        for (int v : hand.get_list())
        {
            hand.remove_dice(v);
            hand.add_dice(DICE_SIZE);
        }
    }

    void remove_dice(int mask)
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

    string save_string() const
    {
        return to_string(cells) + "," + hand.save_string() + "," + to_string(nb_throws) + "," + to_string(score_first);
    }
};

ostream &operator<<(ostream &ost, const State &state)
{
    ost << "(cells = " << bitset<NB_CELLS>(state.cells) << ", hand = " << state.hand << ", throw = "
        << state.nb_throws << ", score = " << state.score_first << "/" << state.score_second << ")";
    return ost;
}

struct StateHash
{
    static void combine(size_t &h, size_t v)
    {
        h ^= v + 0x9e3779b9 + (h << 6) + (h >> 2);
    }

    size_t operator()(const State &state) const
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
};

struct MoveExp
{
    double val;
    int move; // -1 for no move, cell number for cell selection, mask for dice selection

    bool operator<(const MoveExp& other) const
    {
        if (val != other.val) return val < other.val;
        return move < other.move;
    }

    string save_string() const
    {
        return to_string(move) + "," + to_string(val);
    }
};

ostream &operator<<(ostream &ost, const MoveExp& move)
{
    ost << "move = " << move.move << ", E = " << move.val;
    return ost;
}

void debug_tabs(int depth)
{
    for (int i = 0; i < depth; i++) cout << "|  ";
}

unordered_map<State, MoveExp, StateHash> state_memory;
MoveExp find_state_value_probabilistic(State&, int);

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

void save_memory_state()
{
    ofstream fout(SAVE_FILE);
    vector<State> state_list;
    for (const auto& [key, value] : state_memory)
    {
        state_list.push_back(key);
    }
    sort(state_list.begin(), state_list.end());
    for (State state : state_list)
    {
        fout << state.save_string() << "|" << state_memory[state].save_string() << endl;
    }
    fout.close();
}

int bitset_to_int(const std::string& bits)
{
    int value = 0;
    for (char c : bits)
        value = (value << 1) | (c == '1');
    return value;
}

void load_memory_state()
{
    std::ifstream fin(SAVE_FILE);
    if (!fin)
        return;
    state_memory.clear();
    std::string line;
    while (std::getline(fin, line))
    {
        State state;
        MoveExp move_exp;
        char hand_str[256];
        if (sscanf(
                line.c_str(),
                "%d,(%255[^)]),%d,%d|%d,%lf",
                &state.cells,
                hand_str,
                &state.nb_throws,
                &state.score_first,
                &move_exp.move,
                &move_exp.val
            ) != 6)
        {
            continue;
        }

        std::stringstream ss(hand_str);
        std::string token;
        while (std::getline(ss, token, ','))
        {
            if (token == "?")
            {
                state.hand.add_dice(DICE_SIZE);
            }
            else
            {
                state.hand.add_dice(std::stoi(token) - 1);
            }
        }

        state_memory[state] = move_exp;
    }
}

void test_calculate()
{
    cout << "CALCULATING HAND VALUE" << endl;
    Hand hand(NB_DICE, DICE_SIZE);
    cout << "start hand : " << hand << endl;
    State state;
    state.hand = hand;
    state.cells = 0b00000;
    state.nb_throws = 1;
    state.score_first = 0;
    state.score_second = 0;
    cout << "start state : " << state << endl;

    long long int tps_dep = get_ms();
    MoveExp best_move = find_state_value_probabilistic(state);
    long long int tps_fin = get_ms();
    int non_prob_size = 0;
    vector<pair<State, MoveExp>> state_list, non_prob_state_list;
    for (const auto& [key, value] : state_memory)
    {
        if (!key.is_probabilistic_state())
        {
            non_prob_size++;
            non_prob_state_list.push_back({key, value});
        }
        state_list.push_back({key, value});
    }
    sort(state_list.begin(), state_list.end(),
        [](const auto& a, const auto& b)
        {
            return a.first < b.first;
        });
    sort(non_prob_state_list.begin(), non_prob_state_list.end(),
        [](const auto& a, const auto& b)
        {
            return a.first < b.first;
        });
    
    // cout << "ALL STATES :" << endl;
    // for (auto pair : state_list)
    // {
    //     cout << "value of " << pair.first << " : " << pair.second << endl;
    // }
    // cout << "ALL NON PROBABILISTIC STATES :" << endl;
    // for (auto pair : non_prob_state_list)
    // {
    //     cout << "value of " << pair.first << " : " << pair.second << endl;
    // }

    cout << "start state best move : " << best_move << endl;
    cout << "state memory size : " << state_memory.size() << endl;
    cout << "non probabilistic state memory size : " << non_prob_size << endl;
    cout << "execution time : " << tps_fin - tps_dep << "ms" << endl;

    save_memory_state();
}

void test_load()
{
    cout << "LOADING STATE MEMORY" << endl;
    long long int tps_dep = get_ms();
    load_memory_state();
    long long int tps_fin = get_ms();
    vector<State> state_list;
    for (const auto& [key, value] : state_memory)
    {
        state_list.push_back(key);
    }
    sort(state_list.begin(), state_list.end());
    // for (State state : state_list)
    // {
    //     cout << state << " => " << state_memory[state] << endl;
    // }
    cout << "state memory size : " << state_memory.size() << endl;
    cout << "execution time : " << tps_fin - tps_dep << "ms" << endl;
}

int main()
{
    // test_calculate();
    test_load();
}