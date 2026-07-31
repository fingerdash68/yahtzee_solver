#pragma once
#include <cstddef>
#include <iostream>
#include "state.h"
#include "state_memory.h"
#include "utility.h"

MoveExp find_state_value(State &state, int depth = 0);
MoveExp find_state_value_probabilistic(State &state, int depth = 0);