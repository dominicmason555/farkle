#include <iostream>

#include "farkle.hpp"

void
print_all_scores(Farkle& game)
{
    auto players = game.num_players();
    for (uint8_t player = 0; player < players; player++) {
        if (auto score = game.player_score(player)) {
            std::cout << "Player " << static_cast<uint32_t>(player)
                      << " score: " << *score << std::endl;
        }
    }
}

int
main(int argc, char* argv[])
{
    std::cout << "Farkle" << std::endl;
    Farkle farkle{};
    farkle.seed_rng(12345);
    std::cout << "Game State: " << static_cast<uint32_t>(farkle.game_state())
              << std::endl;
    std::cout << "Starting " << farkle.start() << std::endl;
    std::cout << "Game State: " << static_cast<uint32_t>(farkle.game_state())
              << std::endl;
    farkle.add_player();
    farkle.add_player();
    std::cout << "Starting " << farkle.start() << std::endl;
    std::cout << "Game State: " << static_cast<uint32_t>(farkle.game_state())
              << std::endl;
    print_all_scores(farkle);
    return 0;
}
