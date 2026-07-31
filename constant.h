#pragma once
#include "hand_score.h"
using ScoreFunc = int(*)(const Hand&);

const bool DEBUG = false;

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