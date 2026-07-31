#include "state_memory.h"

unordered_map<State, MoveExp, StateHash> state_memory;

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