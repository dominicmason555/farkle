#include <catch2/catch_all.hpp>
#include <cstdint>
#include <optional>

#include "farkle.hpp"

SCENARIO("Farkle Game", "[Farkle]")
{
    GIVEN("A Farkle game")
    {
        Farkle farkle;
        farkle.seed_rng(static_cast<RNGState>(Catch::rngSeed()));

        REQUIRE(farkle.num_players() == 0);
        REQUIRE(farkle.player_score(0) == std::nullopt);
        REQUIRE(farkle.start() == false);
        REQUIRE(farkle.can_add_player() == true);
        REQUIRE(farkle.next_turn() == false);
        REQUIRE(farkle.take_action(Farkle::Action::Roll) ==
                Farkle::ActionResult::Invalid);
        REQUIRE(farkle.take_action(Farkle::Action::Bank) ==
                Farkle::ActionResult::Invalid);

        REQUIRE(farkle.add_player() == true);
        REQUIRE(farkle.num_players() == 1);
        REQUIRE(farkle.add_player() == true);
        REQUIRE(farkle.num_players() == 2);
        REQUIRE(farkle.add_player() == true);
        REQUIRE(farkle.num_players() == 3);

        REQUIRE(farkle.start() == true);
        REQUIRE(farkle.game_state() == Farkle::GameSM::TurnStart);

        WHEN("First roll action taken")
        {
            auto res = farkle.take_action(Farkle::Action::Roll);
            REQUIRE(res != Farkle::ActionResult::Invalid);
            REQUIRE(res != Farkle::ActionResult::Banked);

            THEN("All dice are rolled and are in ascending order")
            {
                REQUIRE(farkle.num_dice() == NUM_DICE);
                auto dice = farkle.dice();
                uint8_t last = 0;
                for (auto i = 0; i < farkle.num_dice(); i++) {
                    REQUIRE(dice[i] >= 1);
                    REQUIRE(dice[i] <= 6);
                    REQUIRE(dice[i] >= last);
                    last = dice[i];
                }
            }
        }
    }
}

SCENARIO("Helpers", "[Farkle]")
{
    GIVEN("6 dice that contain a straight")
    {
        Dice dice = { 6, 5, 4, 3, 2, 1 };
        Farkle::ScoreKinds kinds{};
        WHEN("Sorted and scored")
        {
            Farkle::sort_dice(dice, dice.size());
            auto score = Farkle::score_dice(dice, dice.size(), kinds);
            THEN("They score a straight")
            {
                REQUIRE(
                  Farkle::check_straight(dice) ==
                  SCORES[static_cast<uint8_t>(Farkle::ScoreKind::Straight)]);
                REQUIRE(
                  score ==
                  SCORES[static_cast<uint8_t>(Farkle::ScoreKind::Straight)]);
            }
        }
    }
    GIVEN("6 dice that contain two triple-ones")
    {
        Dice dice = { 1, 1, 1, 1, 1, 1 };
        Farkle::ScoreKinds kinds{};
        WHEN("Sorted and scored")
        {
            Farkle::sort_dice(dice, dice.size());
            auto score = Farkle::score_dice(dice, dice.size(), kinds);
            THEN("They score as two triple-ones, not three pairs of ones")
            {
                REQUIRE(
                  Farkle::check_three_pair(dice) ==
                  SCORES[static_cast<uint8_t>(Farkle::ScoreKind::ThreePair)]);
                REQUIRE(
                  Farkle::check_double_triple(dice) ==
                  SCORES[static_cast<uint8_t>(Farkle::ScoreKind::ThreeOne)] *
                    2);
                REQUIRE(
                  score ==
                  SCORES[static_cast<uint8_t>(Farkle::ScoreKind::ThreeOne)] *
                    2);
            }
        }
    }
    GIVEN("6 dice that contain three ones and three sixes")
    {
        Dice dice = { 6, 1, 6, 1, 6, 1 };
        Farkle::ScoreKinds kinds{};
        WHEN("Sorted and scored")
        {
            Farkle::sort_dice(dice, dice.size());
            auto score = Farkle::score_dice(dice, dice.size(), kinds);
            THEN("They score as triple-one plus triple-six")
            {
                REQUIRE(
                  Farkle::check_double_triple(dice) ==
                  SCORES[static_cast<uint8_t>(Farkle::ScoreKind::ThreeOne)] +
                    SCORES[static_cast<uint8_t>(Farkle::ScoreKind::ThreeSix)]);
                REQUIRE(
                  score ==
                  SCORES[static_cast<uint8_t>(Farkle::ScoreKind::ThreeOne)] +
                    SCORES[static_cast<uint8_t>(Farkle::ScoreKind::ThreeSix)]);
            }
        }
    }
    GIVEN("6 dice that contain 3 pairs")
    {
        Dice dice = { 1, 1, 1, 1, 6, 6 };
        Farkle::ScoreKinds kinds{};
        WHEN("Sorted and scored")
        {
            Farkle::sort_dice(dice, dice.size());
            auto score = Farkle::score_dice(dice, dice.size(), kinds);
            THEN("They score three pairs")
            {
                REQUIRE(
                  Farkle::check_three_pair(dice) ==
                  SCORES[static_cast<uint8_t>(Farkle::ScoreKind::ThreePair)]);
                REQUIRE(
                  score ==
                  SCORES[static_cast<uint8_t>(Farkle::ScoreKind::ThreePair)]);
            }
        }
    }
    GIVEN("6 dice that contain two triple-ones")
    {
        Dice dice = { 1, 1, 1, 1, 1, 1 };
        Farkle::ScoreKinds kinds{};
        WHEN("5 are sorted and scored")
        {
            Farkle::sort_dice(dice, dice.size() - 1);
            auto score = Farkle::score_dice(dice, dice.size() - 1, kinds);
            THEN("They score as a triple-one plus two ones")
            {
                REQUIRE(kinds ==
                        Farkle::ScoreKinds{ Farkle::ScoreKind::One,
                                            Farkle::ScoreKind::One,
                                            Farkle::ScoreKind::ThreeOne,
                                            Farkle::ScoreKind::ThreeOne,
                                            Farkle::ScoreKind::ThreeOne,
                                            Farkle::ScoreKind::Nothing });
                REQUIRE(
                  score ==
                  SCORES[static_cast<uint8_t>(Farkle::ScoreKind::ThreeOne)] +
                    SCORES[static_cast<uint8_t>(Farkle::ScoreKind::One)] * 2);
            }
        }
    }
}
