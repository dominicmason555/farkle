#include <array>
#include <cstdint>
#include <optional>

constexpr uint8_t NUM_DICE = 6;
constexpr uint8_t MAX_PLAYERS = 10;
constexpr uint8_t WAYS_TO_SCORE = 11;

using Die = uint8_t;
using Dice = std::array<Die, NUM_DICE>;
using WhichDice = std::array<bool, NUM_DICE>;
using Score = uint32_t;
using Scores = std::array<Score, MAX_PLAYERS>;
using Player = uint8_t;
using IsOverCap = std::array<bool, MAX_PLAYERS>;
using RNGState = uint32_t;

constexpr std::array<Score, WAYS_TO_SCORE> SCORES = { 0,    50,   100, 200,
                                                      300,  400,  500, 600,
                                                      1000, 1000, 1500 };

class Farkle
{
  public:
    Farkle()
      : state() {};

    enum class GameSM
    {
        Initial = 0,
        TurnStart = 1,
        TurnRolling = 2,
        TurnOver = 3,
        Finished = 4,
    };

    enum class ActionResult
    {
        Invalid = 0,
        Roll = 1,
        HotDice = 2,
        Farkled = 3,
        Banked = 4,
    };

    enum class Action
    {
        Roll = 0,
        Bank = 1,
    };

    enum class ScoreKind
    {
        Nothing = 0,    //    0 Points
        Five = 1,       //   50 Points
        One = 2,        //  100 Points
        ThreeTwo = 3,   //  200 Points
        ThreeThree = 4, //  300 Points
        ThreeFour = 5,  //  400 Points
        ThreeFive = 6,  //  500 Points
        ThreeSix = 7,   //  600 Points
        ThreeOne = 8,   // 1000 Points
        ThreePair = 9,  // 1000 Points
        Straight = 10,  // 1500 Points
    };

    using ScoreKinds = std::array<ScoreKind, NUM_DICE>;

    struct GameState
    {
        Scores scores;
        Dice dice;
        IsOverCap is_over_cap;
        ScoreKinds score_kinds;
        Score cap;
        Score roll_score;
        Score turn_score;
        RNGState rng_state;
        uint32_t turn_num;
        uint8_t num_players;
        uint8_t num_dice;
        Player current_player;
        GameSM game_state;
    };

    GameSM game_state();

    uint8_t num_players();

    std::optional<Score> player_score(Player player);

    bool start();

    bool can_add_player();

    bool add_player();

    ActionResult take_action(Action action);

    bool next_turn();

    uint8_t num_dice();

    uint32_t turn_num();

    void seed_rng(RNGState seed);

    RNGState random_number();

    Die roll_die();

    Dice dice();

    ActionResult roll();

    ActionResult bank();

    void prepare_turn();

    static RNGState xorshift32(RNGState& state);

    static Score check_double_triple(const Dice& dice);

    static Score check_straight(const Dice& dice);

    static Score check_three_pair(const Dice& dice);

    static Score check_triple(const Dice& dice,
                              const uint8_t num_dice,
                              uint8_t& pos);

    static Score triple_to_score(Die die);

    static ScoreKind die_to_trip_kind(const Die die);

    static Score score_dice(const Dice& dice,
                            const uint8_t num_dice,
                            ScoreKinds& kind);

    static void sort_dice(Dice& dice, uint8_t num_dice);

  private:
    GameState state;
};
