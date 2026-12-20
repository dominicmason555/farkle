#include <array>
#include <cstdint>

namespace farkle {

constexpr uint8_t NUM_DICE = 6U;
constexpr uint8_t MAX_PLAYERS = 10U;
constexpr uint8_t WAYS_TO_SCORE = 11U;

using Die = uint8_t;
using Dice = std::array<Die, NUM_DICE>;
using WhichDice = std::array<bool, NUM_DICE>;
using Score = uint32_t;
using Scores = std::array<Score, MAX_PLAYERS>;
using Player = uint8_t;
using RNGState = uint32_t;

constexpr std::array<Score, WAYS_TO_SCORE> SCORES = { 0U,    50U,   100U, 200U,
                                                      300U,  400U,  500U, 600U,
                                                      1000U, 1000U, 1500U };

class Farkle
{
  public:
    Farkle()
      : state() {};

    enum class GameSM
    {
        Initial = 0U,
        TurnStart = 1U,
        TurnRolling = 2U,
        TurnOver = 3U,
        Finished = 4U,
    };

    enum class ActionResult
    {
        Invalid = 0U,
        Roll = 1U,
        HotDice = 2U,
        Farkled = 3U,
        Banked = 4U,
    };

    enum class Action
    {
        Roll = 0U,
        Bank = 1U,
    };

    enum class ScoreKind
    {
        Nothing = 0U,    //    0 Points
        Five = 1U,       //   50 Points
        One = 2U,        //  100 Points
        ThreeTwo = 3U,   //  200 Points
        ThreeThree = 4U, //  300 Points
        ThreeFour = 5U,  //  400 Points
        ThreeFive = 6U,  //  500 Points
        ThreeSix = 7U,   //  600 Points
        ThreeOne = 8U,   // 1000 Points
        ThreePair = 9U,  // 1000 Points
        Straight = 10U,  // 1500 Points
    };

    using ScoreKinds = std::array<ScoreKind, NUM_DICE>;

    struct GameState
    {
        Scores scores;
        Dice dice;
        ScoreKinds score_kinds;
        Score cap;
        Score roll_score;
        Score turn_score;
        Score score_cap;
        RNGState rng_state;
        uint32_t turn_num;
        uint8_t num_players;
        uint8_t num_dice;
        uint8_t last_num_dice;
        Player current_player;
        GameSM game_state;
        ActionResult result;
    };

    // Getters

    Dice dice() const;

    GameSM game_state() const;

    Player current_player() const;

    ActionResult result() const;

    Score roll_score() const;

    Score score_cap() const;

    Score turn_score() const;

    ScoreKinds score_kinds() const;

    bool can_add_player() const;

    bool player_score(const Player player, Score& score) const;

    uint32_t turn_num() const;

    uint8_t num_dice() const;

    uint8_t last_num_dice() const;

    uint8_t num_players() const;

    // Game actions

    void set_score_cap(Score score);

    bool add_player();

    ActionResult take_action(Action action);

    void seed_rng(RNGState seed);

    RNGState random_number();

    Die roll_die();

    ActionResult roll();

    ActionResult bank();

    bool prepare_turn();

    // Statics

    static RNGState xorshift32(RNGState& state);

    static Score check_double_triple(const Dice& dice);

    static Score check_straight(const Dice& dice);

    static Score check_three_pair(const Dice& dice);

    static Score check_triple(const Dice& dice,
                              const uint8_t num_dice,
                              uint8_t& pos);

    static Score triple_to_score(const Die die);

    static ScoreKind die_to_trip_kind(const Die die);

    static Score score_dice(const Dice& dice,
                            const uint8_t num_dice,
                            ScoreKinds& kind);

    static void sort_dice(Dice& dice, const uint8_t num_dice);

  private:
    GameState state;
};

}
