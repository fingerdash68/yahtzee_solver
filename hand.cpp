#include "hand.h"

Hand::Hand()
{}

Hand::Hand(initializer_list<int> values)
{
    for (int v : values)
    {
        add_dice(v);
    }
}

Hand::Hand(int n, int v = 0)
{
    for (int i = 0; i < n; i++)
    {
        add_dice(v);
    }
}

void Hand::add_dice(int nb)
{
    dices_freq[nb]++;
}

bool Hand::remove_dice(int nb)
{
    bool ans = dices_freq[nb];
    if (ans) dices_freq[nb]--;
    return ans;
}

bool Hand::operator==(const Hand &other) const
{
    return dices_freq == other.dices_freq;
}

bool Hand::operator<(const Hand &other) const
{
    return get_list() < other.get_list();
}

vector<int> Hand::get_list() const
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

string Hand::save_string() const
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