# BlackjackCpp

A C++20 blackjack engine and interactive terminal application featuring automated basic-strategy players, configurable multi-deck shoes, and an object-oriented gameplay model. The project supports both automated gameplay and interactive play alongside computer-controlled players.

The engine models the blackjack round lifecycle, from initial card distribution and strategy selection to split-hand execution, dealer play, and individual hand outcome determination.

## Features

- **Two gameplay modes:** automated gameplay or interactive gameplay with optional computer-controlled opponents.
- **Configurable games:** one to six player seats, one to six decks through the terminal interface, and optional manual or randomized seat assignment for the human player.
- **Automated basic strategy:** decisions based on pair splitting, hard totals, soft totals, dealer upcards, and move eligibility.
- **Blackjack mechanics:** hitting, standing, doubling down, splitting and resplitting up to four hands per player, automatic Ace valuation, natural blackjack detection, and win/loss/push determination.
- **Shoe simulation:** standard 52-card deck generation, randomized shuffling using `std::mt19937`, randomized cut-card placement, and card depletion handling.
- **Dynamic terminal interface:** live round updates, concealed dealer cards, active-hand indicators, individual hand totals, move histories, and round results.
- **Multi-round gameplay:** persistent player turn histories and a shared shoe across rounds, with new rounds prevented once the cut card is reached.

## Gameplay

On startup, configure the number of players and decks, then choose whether to participate. In automated mode, computer-controlled players make decisions using basic strategy. In interactive mode, the human player can select from the available actions on each turn.

| Input | Action |
| --- | --- |
| `H` | Hit |
| `S` | Stay |
| `D` | Double down, when available |
| `P` | Split, when available |

The terminal refreshes as players take their turns and reveals the dealer's complete hand at the appropriate stage of gameplay.

### Example round results

```text
=================================== ROUND 1 ====================================
Player       Hand   Cards                    Value    Moves           Status
--------------------------------------------------------------------------------
Player 1     1      K♠ 8♥                    18       St              Loss
Player 2     1      5♣ 6♦ K♥                 21       DD              Win
Player 3     1      8♠ Q♦                    18       Sp St           Loss
Player 3     2      8♦ 3♣ J♥                 21       H St            Win
Dealer       1      9♣ 10♠                   19       St              Complete
================================================================================
```

*Illustrative output. Actual hands and results vary with each shuffled shoe.*

## Blackjack rules

The automated strategies implement the following rule set:

- The dealer hits on soft 17 and stands on hard 17 or higher.
- Doubling down is permitted on initial two-card hands that have not been split.
- Only cards of matching rank are eligible for splitting.
- A player may resplit until reaching a maximum of four hands.
- The automated basic strategy applies special drawing restrictions to split Aces.
- A natural blackjack is an initial two-card Ace and ten-value card; a two-card 21 following a split is not a natural blackjack.
- The dealer's natural blackjack ends the round before player turns are processed.

The application focuses on gameplay decisions and hand outcomes rather than monetary betting, bankrolls, or payout accounting.

## Architecture

The project separates game configuration, round orchestration, domain objects, decision-making strategies, and terminal I/O into distinct classes.

| Component | Responsibility |
| --- | --- |
| `GameController` | Configures and executes a game session; handles gameplay exceptions. |
| `Game` | Owns the shoe and players, configures player strategies, and initiates rounds. |
| `Round` | Initializes player turns, deals initial cards, and coordinates round execution. |
| `Player` | Maintains player identity, seat assignment, strategy, and turn history. |
| `Turn` | Executes gameplay decisions, processes split hands, and records moves per hand. |
| `Hand` | Calculates hand values, handles splitting, and evaluates blackjack outcomes. |
| `Card` | Represents card rank, suit, value, and display notation. |
| `Shoe` | Manages deck population, shuffling, card drawing, and cut-card penetration. |
| `Strategy` | Defines the polymorphic interface for gameplay decisions. |
| `GameIO` | Handles terminal rendering, configuration prompts, and interactive input. |
| `DeckFactory` | Generates standard decks of playing cards. |

### Design patterns

**Strategy pattern** — Gameplay decisions are delegated to interchangeable strategy implementations through a common `Strategy` interface:

- `BasicStrategy`: automated decisions based on the player's hand and dealer upcard.
- `DealerStrategy`: dealer-specific hitting and standing rules.
- `LivePlayerStrategy`: translates validated human input into gameplay moves.

The `Turn` class executes the returned move without having to implement each decision-making strategy itself.

**Builder pattern** — `Game::GameBuilder` provides a fluent interface for game configuration and validates player and seat settings before constructing a game.

```cpp
Game game = Game::builder()
    .setNumDecks(6)
    .setNumPlayers(4)
    .withLivePlayer(true)
    .setLivePlayerSeat(2)
    .build();

game.playNextRound();
```

**Factory pattern** — `DeckFactory` centralizes deck creation, allowing `Shoe` to populate itself from reusable standard decks.

### Source layout

```text
src/
├── main.cpp
├── controllers/
│   └── GameController.h/.cpp
├── model/
│   ├── Card.h/.cpp
│   ├── Game.h/.cpp
│   ├── Hand.h/.cpp
│   ├── Player.h/.cpp
│   ├── Round.h/.cpp
│   ├── Shoe.h/.cpp
│   └── Turn.h/.cpp
├── strategy/
│   ├── Strategy.h
│   ├── BasicStrategy.h/.cpp
│   ├── DealerStrategy.h/.cpp
│   ├── LivePlayerStrategy.h/.cpp
│   └── Move.h/.cpp
├── utils/
│   ├── DeckFactory.h/.cpp
│   └── GameIO.h/.cpp
└── exceptions/
```

## Build and run

### Requirements

- A C++20 compiler and standard library with support for `std::format` and C++20 ranges.
- CMake.
- GoogleTest for the automated test suite.
- A terminal with ANSI escape sequence and Unicode support for the intended gameplay display.

From the repository root:

```bash
cmake -S . -B build
cmake --build build
./build/BlackjackCpp
```

The project can also be opened and built using a CMake-compatible IDE such as CLion.

## Testing

The project has **551 passing automated tests** written with GoogleTest, as of the current development revision.

The test suite exercises domain behavior and gameplay scenarios, including:

- Card values and hand valuation, including multiple Aces and soft totals.
- Natural blackjack detection and hand outcome comparisons.
- Basic strategy decisions across player hands and dealer upcards.
- Pair-splitting fallbacks and double-down eligibility.
- Turn execution, repeated splitting, and maximum-hand boundaries.
- Shoe initialization, deck composition, and cut-card behavior.

Parameterized tests cover combinations of hard totals, soft totals, pair splits, and three-card hands. Diagnostic traces identify the specific card combination and expected move when a strategy test fails.

For reproducible gameplay tests, `Shoe` provides a constructor that accepts a predefined card sequence without shuffling. Terminal rendering and artificial gameplay delays can also be disabled through `GameIO::setGameplayOutputEnabled(false)`.

To run the GoogleTest executable after building:

```bash
./build/BlackjackCppTests
```

## Technologies

- **Language:** C++20
- **Build system:** CMake
- **Testing:** GoogleTest
- **Standard library:** containers, random number generation, ranges, string formatting, exception handling, and chrono/thread utilities

## Author

Jacob Candelaria
