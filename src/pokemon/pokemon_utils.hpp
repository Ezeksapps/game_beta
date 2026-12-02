#pragma once

#include <string>
#include <array>
#include "pokemon_common.h"
#include "pokemon_common.hpp"

#include "json.hpp"

using json = nlohmann::json;

// descriptor for a Pokemon object, used because creating an actual Pokemon object will immediately
// cause the renderer to display it, and the game should only display the two Pokemon actively battling,
// not the whole party
struct PokemonDesc {
    std::string spcname;
    std::string name;
    Nature nature;
    Stats stats;
    std::array<std::string, 4> moveset; // the Move structures are loaded as needed, just store their str IDs
    int level;
    int hp;     // The HP value in stats is the max HP, this is the Pokemon's actual HP
    int exp;
    bool hasHiddenAbility;
};

/* Pre-loader functions for JSON data needed for handling Pokemon-type Entity instances */

Ability strToAbility(const std::string& str);
Nature strToNature(const std::string& str);
Type strToType(const std::string& str);
// may also need reverse funcs (for saves)

Stats parseStatsJson(const json& json);

std::array<Move, 4> createMovesetFromIDs(const std::array<std::string, 4>& moveset);
// used for damage calculation
float getMoveEffectivenessMultiplier(const Type& moveType, const std::array<Type, 2>& targetTypes);
