#include <bits/stdc++.h>
#include "hand.h"
#include "state.h"
#include "exploration.h"
#include "state_memory.h"
#include "statistics.h"
using namespace std;

void test_calculate()
{
    cout << "CALCULATING HAND VALUE" << endl;
    Hand hand(NB_DICE, DICE_SIZE);
    cout << "start hand : " << hand << endl;
    State state;
    state.hand = hand;
    state.cells = 0b0000000000000;
    state.nb_throws = 1;
    state.score_first = 0;
    state.score_second = 0;
    state.can_yahtzee_bonus = true;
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

    // save_memory_state();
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

void test_stats()
{
    cout << "SHOWING STATS" << endl;
    map<int, int> stats_nb_filled = group_by_nb_filled();
    cout << "grouped by nb filled :" << endl << stats_nb_filled;
}

int main()
{
    test_calculate();
    // test_load();
    test_stats();
}