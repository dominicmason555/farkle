#include <cstdint>
#include <cstdlib>
#include <iostream>
#include <random>
#include <string>

#include "farkle.hpp"

using namespace farkle;

struct game_data
{
    Farkle farkle;
    std::vector<std::string> player_names;
};

void
print_all_scores(const game_data& game)
{
    auto players = game.farkle.num_players();
    Score score = 0;
    std::cout << "\nScores:" << std::endl;
    for (uint8_t player = 0; player < players; player++) {
        if (game.farkle.player_score(player, score)) {
            auto name = game.player_names[player];
            std::cout << "Player " << static_cast<uint32_t>(player) + 1 << ": "
                      << name << " score: " << score << std::endl;
        }
    }
}

void
print_dice(const Farkle& game)
{
    const auto dice = game.dice();
    const auto scoring = game.score_kinds();
    std::cout << "\n";
    for (uint8_t die = 0; die < game.last_num_dice(); die++) {
        std::cout << " [ " << static_cast<uint32_t>(dice[die]) << " ]";
    }
    std::cout << "\n";
    for (uint8_t die = 0; die < game.last_num_dice(); die++) {
        bool scored = scoring[die] != Farkle::ScoreKind::Nothing;
        std::cout << (scored ? "   ^  " : "      ");
    }
    std::cout << "\n" << std::endl;
}

void
print_separator()
{
    std::cout << "\n" << std::string(80, '=') << "\n" << std::endl;
}

std::string
get_line()
{
    std::string input;
    std::getline(std::cin, input);
    if (!std::cin.good()) {
        std::exit(EXIT_SUCCESS);
    }
    return input;
}

Farkle::Action
get_roll_or_bank()
{
    bool chosen = false;
    auto action = Farkle::Action::Roll;
    while (!chosen) {
        std::cout << "\nEnter R to roll or B to bank, then press <Enter>\n>>> ";
        auto input = get_line();
        if (input.size() >= 1) {
            if ((input[0] == 'r') || (input[0] == 'R')) {
                chosen = true;
            } else if ((input[0] == 'b') || (input[0] == 'B')) {
                action = Farkle::Action::Bank;
                chosen = true;
            }
        }
    }
    return action;
}

void
prompt_turn_start(game_data& game)
{
    print_separator();
    auto name = game.player_names[game.farkle.current_player()];
    std::cout << "Turn " << game.farkle.turn_num() << ", " << name
              << "'s turn\nPress <Enter> to roll" << std::endl;
    get_line();
    game.farkle.take_action(Farkle::Action::Roll);
}

void
prompt_turn_rolling(game_data& game)
{
    print_separator();
    auto name = game.player_names[game.farkle.current_player()];
    std::cout << "Turn " << game.farkle.turn_num() << ", " << name
              << " rolled:" << std::endl;
    print_dice(game.farkle);
    std::cout << "Turn score: " << game.farkle.turn_score()
              << ", Roll score: " << game.farkle.roll_score() << std::endl;

    if (game.farkle.result() == Farkle::ActionResult::HotDice) {
        std::cout << "Hot dice! All scored so roll 6 again" << std::endl;
    }
    std::cout << static_cast<uint32_t>(game.farkle.num_dice())
              << " dice left to roll" << std::endl;
    auto action = get_roll_or_bank();
    game.farkle.take_action(action);
}

void
prompt_turn_over(game_data& game)
{
    print_separator();
    std::cout << "Turn over" << std::endl;
    auto name = game.player_names[game.farkle.current_player()];
    std::cout << "\nTurn " << game.farkle.turn_num() << ", " << name;
    if (game.farkle.result() == Farkle::ActionResult::Banked) {
        Score score = 0;
        game.farkle.player_score(game.farkle.current_player(), score);
        std::cout << " banked " << game.farkle.turn_score()
                  << " for a total of " << score << std::endl;
    } else {
        Score score = 0;
        game.farkle.player_score(game.farkle.current_player(), score);
        std::cout << " farkled so their score is still " << score << std::endl;
    }
    print_all_scores(game);
    get_line();
    game.farkle.prepare_turn();
}

void
prompt_finished(game_data& game)
{
    print_separator();
    std::cout << "Game over" << std::endl;
    auto name = game.player_names[game.farkle.current_player()];
    std::cout << "The winner is " << name << "!\nTook "
              << game.farkle.turn_num() << " turns " << std::endl;
    print_all_scores(game);
    get_line();
}

void
game_loop(game_data& game)
{
    bool done = false;
    while (!done) {
        switch (game.farkle.game_state()) {
            case Farkle::GameSM::Initial: {
                std::exit(EXIT_FAILURE);
            }
            case Farkle::GameSM::TurnStart: {
                prompt_turn_start(game);
                break;
            }
            case Farkle::GameSM::TurnRolling: {
                prompt_turn_rolling(game);
                break;
            }
            case Farkle::GameSM::TurnOver: {
                prompt_turn_over(game);
                break;
            }
            case Farkle::GameSM::Finished: {
                prompt_finished(game);
                done = true;
                break;
            }
        }
    }
}

void
add_players_set_cap_loop(game_data& game)
{
    bool players = false;
    while (!players) {
        std::cout << "Enter player name, or press <Enter> to begin\n>>> ";
        auto input = get_line();
        if (input.size()) {
            if (game.farkle.add_player()) {
                game.player_names.push_back(input);
            } else {
                std::cout << "Failed to add player" << std::endl;
            }
        } else {
            if (game.farkle.num_players() > 0) {
                players = true;
            } else {
                std::cout << "Can't play without players" << std::endl;
            }
        }
    }
    Score cap = 0;
    while (cap == 0) {
        std::cout << "Enter score cap e.g. 10000\n>>> ";
        auto input = get_line();
        auto num = std::strtoul(input.c_str(), nullptr, 10);
        if ((num > 0) && (num < UINT32_MAX)) {
            cap = num;
            game.farkle.set_score_cap(cap);
            if (game.farkle.prepare_turn()) {
                std::cout << "Starting game with cap of " << cap << std::endl;
            } else {
                std::cout << "Invalid score" << std::endl;
            }
        } else {
            std::cout << "Invalid score" << std::endl;
        }
    }
}

int
main(int argc, char* argv[])
{
    print_separator();
    std::cout << "Farkle (the game)" << std::endl;
    print_separator();

    game_data game{};

    // Fancy random number to waste by feeding it to xorshift
    std::random_device random;
    std::default_random_engine random_engine(random());
    std::uniform_int_distribution<uint32_t> distribution(1000, 1000000000);
    game.farkle.seed_rng(distribution(random_engine));

    add_players_set_cap_loop(game);
    game_loop(game);

    return EXIT_SUCCESS;
}
