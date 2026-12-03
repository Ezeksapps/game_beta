#include "trainer.hpp"
#include "../fileio.hpp"
#include <json.hpp>

#include "../pokemon/pokemon_utils.hpp"

#include <iostream>

using json = nlohmann::json;

Trainer::Trainer(const std::string& animJsonFilepath, const int& index)
: Entity(animJsonFilepath, index) {}

Trainer::~Trainer() {}

void Trainer::loadTeamJSON(const json& teamJson) {
    // This team is the trainer's team of Pokemon, these will be represented as Pokemon descriptors

    int counter = 0;
    for (const json& pokemon : teamJson) {

        int hp = pokemon["hp"];
        Stats stats = parseStatsJson(pokemon["stats"]);

        PokemonDesc desc = {
            .spcname          = pokemon["spcname"],
            .name             = pokemon["name"],
            .nature           = strToNature(pokemon["nature"]),
            .stats            = stats,
            .moveset          = pokemon["moveset"],
            .level            = pokemon["level"],
            // The ternary stops anyone from changing the HP to any value > stats.hp, which is the pokemon's max HP
            .hp               = (hp <= stats.hp) ? hp : stats.hp,
            .exp              = pokemon["exp"],
            .hasHiddenAbility = pokemon["hasHiddenAbility"]
        };
        m_team[counter] = desc;
        ++counter;
    }
}

void Trainer::loadEntityJSON(const std::string& filepath) {
    const char* entityJson = readJsonAsset(filepath.c_str());

    if (m_index > 0) { // the player has no dialogue or pre-defined behaviour

        json dialogStrings = json::parse(entityJson)["dialog"];

        for (json::iterator it = dialogStrings.begin(); it != dialogStrings.end(); ++it) {
            m_dialogStrings.emplace(it.key(), it.value());
        }
    }

    json team = json::parse(entityJson)["team"];
    loadTeamJSON(team);
}

const std::array<PokemonDesc, 6>& Trainer::getTeam() { return m_team; }
