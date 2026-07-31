#pragma once

unordered_map<State, MoveExp, StateHash> state_memory;
void save_memory_state();
void load_memory_state();