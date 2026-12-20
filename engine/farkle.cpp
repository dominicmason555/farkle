#include "farkle.hpp"
#include <array>
#include <cstdint>

using namespace farkle;

uint32_t
Farkle::turn_num() const
{
    return state.turn_num;
}

uint8_t
Farkle::last_num_dice() const
{
    return state.last_num_dice;
}

Farkle::ScoreKinds
Farkle::score_kinds() const
{
    return state.score_kinds;
}

Dice
Farkle::dice() const
{
    return state.dice;
}

uint8_t
Farkle::num_dice() const
{
    return state.num_dice;
}

Score
Farkle::score_cap() const
{
    return state.score_cap;
}

Score
Farkle::roll_score() const
{
    return state.roll_score;
}

Farkle::ActionResult
Farkle::result() const
{
    return state.result;
}

Player
Farkle::current_player() const
{
    return state.current_player;
}

Score
Farkle::turn_score() const
{
    return state.turn_score;
}

uint8_t
Farkle::num_players() const
{
    return state.num_players;
}

bool
Farkle::player_score(const Player player, Score& score) const
{
    bool can = player < state.num_players;
    if (can) {
        score = state.scores[player];
    }
    return can;
}

bool
Farkle::can_add_player() const
{
    return (state.game_state == GameSM::Initial) &&
           (state.num_players < MAX_PLAYERS);
}

Farkle::GameSM
Farkle::game_state() const
{
    return state.game_state;
}

/**
 * Adapted/stolen from https://en.wikipedia.org/wiki/Xorshift
 **/
RNGState
Farkle::xorshift32(RNGState& state)
{
    uint32_t x = state;
    x ^= x << 13;
    x ^= x >> 17;
    x ^= x << 5;
    return state = x;
}

/**
 * Simple, stupid, small selection sort
 **/
void
Farkle::sort_dice(Dice& dice, uint8_t num_dice)
{
    for (uint8_t round = 0; round < num_dice; round++) {
        uint8_t min_pos = round;
        Die first = dice[round];
        for (uint8_t die = round + 1; die < num_dice; die++) {
            if (dice[die] < dice[min_pos]) {
                min_pos = die;
            }
        }
        if (min_pos != round) {
            dice[round] = dice[min_pos];
            dice[min_pos] = first;
        }
    }
}

bool
Farkle::add_player()
{
    bool can = can_add_player();
    if (can) {
        state.num_players++;
    }
    return can;
}

void
Farkle::set_score_cap(Score score)
{
    state.score_cap = score;
}

bool
Farkle::prepare_turn()
{
    bool over = state.game_state == GameSM::TurnOver;
    bool starting = state.game_state == GameSM::Initial &&
                    state.num_players > 0 && state.score_cap > 0;
    bool won = false;
    if (over) {
        state.current_player = (state.current_player + 1) % state.num_players;
        if (state.scores[state.current_player] > state.score_cap) {
            won = true;
            state.game_state = GameSM::Finished;
        }
    }
    if (!won && (over || starting)) {
        state.num_dice = NUM_DICE;
        state.last_num_dice = NUM_DICE;
        state.turn_num += 1;
        state.turn_score = 0;
        state.roll_score = 0;
        state.score_kinds = {}; // All Nothing
        state.game_state = GameSM::TurnStart;
    }
    return over || starting || won;
}

RNGState
Farkle::random_number()
{
    state.rng_state = xorshift32(state.rng_state);
    return state.rng_state;
}

void
Farkle::seed_rng(RNGState seed)
{
    state.rng_state = seed;
}

Die
Farkle::roll_die()
{
    return 1 + random_number() % 6;
}

Farkle::ActionResult
Farkle::take_action(Farkle::Action action)
{
    auto res = Farkle::ActionResult::Invalid;
    switch (action) {
        case Farkle::Action::Roll: {
            if (state.game_state == GameSM::TurnStart ||
                state.game_state == GameSM::TurnRolling) {
                res = roll();
            }
            break;
        }
        case Farkle::Action::Bank: {
            if (state.game_state == GameSM::TurnRolling) {
                res = bank();
            }
            break;
        }
    }
    state.result = res;
    return res;
}

Score
Farkle::check_straight(const Dice& dice)
{
    Score score = SCORES[static_cast<uint8_t>(Farkle::ScoreKind::Straight)];
    for (uint8_t i = 0; i < NUM_DICE; i++) {
        if (dice[i] != i + 1)
            score = 0;
    }
    return score;
}

Score
Farkle::check_three_pair(const Dice& dice)
{
    Score score = 0;
    if ((dice[0] == dice[1]) && (dice[2] == dice[3]) && (dice[4] == dice[5])) {
        score = SCORES[static_cast<uint8_t>(Farkle::ScoreKind::ThreePair)];
    }
    return score;
}

Farkle::ScoreKind
Farkle::die_to_trip_kind(const Die die)
{
    auto res = Farkle::ScoreKind::Nothing;
    switch (die) {
        case 1: {
            res = Farkle::ScoreKind::ThreeOne;
            break;
        }
        case 2: {
            res = Farkle::ScoreKind::ThreeTwo;
            break;
        }
        case 3: {
            res = Farkle::ScoreKind::ThreeThree;
            break;
        }
        case 4: {
            res = Farkle::ScoreKind::ThreeFour;
            break;
        }
        case 5: {
            res = Farkle::ScoreKind::ThreeFive;
            break;
        }
        case 6: {
            res = Farkle::ScoreKind::ThreeSix;
            break;
        }
    }
    return res;
}

Score
Farkle::triple_to_score(const Die die)
{
    const auto kind = die_to_trip_kind(die);
    return SCORES[static_cast<uint8_t>(kind)];
}

Score
Farkle::check_double_triple(const Dice& dice)
{
    Score score = 0;
    if ((dice[0] == dice[1]) && (dice[0] == dice[2]) && (dice[3] == dice[4]) &&
        (dice[3] == dice[5])) {
        // First check first triple at 0-2, then second at 3-5
        score = triple_to_score(dice[0]) + triple_to_score(dice[3]);
    }
    return score;
}

// Note: this assumes double-triple has already been ruled out so there can only
// be one triple to find
Score
Farkle::check_triple(const Dice& dice, const uint8_t num_dice, uint8_t& pos)
{
    pos = 0;
    Score score = 0;
    if (num_dice >= 3) {
        for (uint8_t die = 0; die < (num_dice - 2); die++) {
            if (dice[die] == dice[die + 1] && dice[die] == dice[die + 2]) {
                score = triple_to_score(dice[die]);
                pos = die;
            }
        }
    }
    return score;
}

// TODO: what about only choosing some
// Only the maximum score given the chosen dice is possible
// Assumes sorted dice
Score
Farkle::score_dice(const Dice& dice, const uint8_t num_dice, ScoreKinds& kind)
{
    Score score = 0;
    const auto all = num_dice == NUM_DICE;

    // Mutually exclusive scores, these three use all dice so exclude all others
    // only possible if all 6 dice rolled
    if (all) {
        auto straight_score = check_straight(dice);
        if (score < straight_score) {
            score = straight_score;
            for (uint8_t die = 0; die < num_dice; die++) {
                kind[die] = Farkle::ScoreKind::Straight;
            }
        }

        auto three_pair_score = check_three_pair(dice);
        if (score < three_pair_score) {
            score = three_pair_score;
            for (uint8_t die = 0; die < num_dice; die++) {
                kind[die] = Farkle::ScoreKind::ThreePair;
            }
        }

        Score dub_trip_score = check_double_triple(dice);
        if (score < dub_trip_score) {
            score = dub_trip_score;
            for (uint8_t die = 0; die < num_dice; die++) {
                kind[die] = die_to_trip_kind(dice[die]);
            }
        }
    }

    // The triples are exclusive with the above scores, but can have individual
    // dice score as well
    uint8_t trip_pos = 0;
    Score trip_score = check_triple(dice, num_dice, trip_pos);
    if (score < trip_score) {
        score = trip_score;
        auto trip_kind = die_to_trip_kind(dice[trip_pos]);
        for (uint8_t die = trip_pos; die < trip_pos + 3; die++) {
            kind[die] = trip_kind;
        }
    }

    // The remaining ones and fives, if they're not used as part of a better
    // score
    for (uint8_t die = 0; die < num_dice; die++) {
        if (kind[die] == Farkle::ScoreKind::Nothing) {
            if (dice[die] == 1) {
                kind[die] = Farkle::ScoreKind::One;
                score += SCORES[static_cast<uint32_t>(kind[die])];
            } else if (dice[die] == 5) {
                kind[die] = Farkle::ScoreKind::Five;
                score += SCORES[static_cast<uint32_t>(kind[die])];
            }
        }
    }

    return score;
}

Farkle::ActionResult
Farkle::bank()
{
    state.scores[state.current_player] += state.turn_score;
    state.game_state = GameSM::TurnOver;
    return ActionResult::Banked;
}

Farkle::ActionResult
Farkle::roll()
{
    state.last_num_dice = state.num_dice;
    for (uint8_t i = 0; i < state.num_dice; i++) {
        state.dice[i] = roll_die();
    }
    state.score_kinds = {};
    sort_dice(state.dice, state.num_dice);
    state.roll_score =
      score_dice(state.dice, state.num_dice, state.score_kinds);

    bool hot_dice = true;
    bool farkled = true;
    uint8_t num_left = 0;
    for (uint8_t i = 0; i < state.num_dice; i++) {
        if (state.score_kinds[i] != ScoreKind::Nothing) {
            farkled = false; // Farkled if none scored, turn over
        } else {
            hot_dice = false; // Hot dice if all scored, roll all again
            num_left++;
        }
    }
    if (!farkled) {
        state.turn_score += state.roll_score;
    }
    state.num_dice = farkled ? 0 : (hot_dice ? NUM_DICE : num_left);
    state.game_state = farkled ? GameSM::TurnOver : GameSM::TurnRolling;
    return hot_dice ? ActionResult::HotDice
                    : (farkled ? ActionResult::Farkled : ActionResult::Roll);
}
