#include "statistics.h"

map<int, int> group_by_nb_filled()
{
    map<int, int> answer;
    for (const auto& [state, value] : state_memory)
    {
        int nb_filled = state.nb_cells_filled();
        if (answer.count(nb_filled) == 0)
        {
            answer[nb_filled] = 1;
        }
        else
        {
            answer[nb_filled] += 1;
        }
    }
    return answer;
}