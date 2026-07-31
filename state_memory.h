#pragma once
#include <unordered_map>
#include <fstream>
#include <sstream>
#include "state.h"
#include "exploration.h"

extern unordered_map<State, MoveExp, StateHash> state_memory;

void save_memory_state();
void load_memory_state();