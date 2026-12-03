#include "pokemon.hpp"
#include "../fileio.hpp"
#include "pokemon_common.h"
#include "pokemon_common.hpp"

json loadPokemonData(const PokemonDesc& desc) {
    std::string spcDataFilepath = "assets/data/pokemon/" + desc.spcname + ".json";
    return json::parse(readJsonAsset(spcDataFilepath.c_str()));
}

Pokemon::Pokemon(const PokemonDesc& desc, const int& index) : Pokemon(desc, loadPokemonData(desc), index) {}
Pokemon::Pokemon(const PokemonDesc& desc, const json spcDataJson, const int& index) : Entity(spcDataJson["sprites"], index) {

    m_spcname = desc.spcname, m_nature = desc.nature;
    m_moveset = createMovesetFromIDs(desc.moveset);
    m_stats = desc.stats, m_name = desc.name, m_level = desc.level, m_hp = desc.hp;

    /* --- Parse species data --- */

    bool isSingleType = !spcDataJson["types"].is_array();
    bool hasSingleAbility = !spcDataJson["abilities"].is_array();

    std::array<Type, 2> types;
    if (isSingleType) types = { strToType(spcDataJson["types"].get<std::string>()), TYPE_COUNT };
    else types = { strToType(spcDataJson["types"][0]), strToType(spcDataJson["types"][1]) };

    std::array<Ability, 2> abilities;
    if (hasSingleAbility) abilities = { strToAbility(spcDataJson["abilities"].get<std::string>()), ABILITY_COUNT };
    else abilities = { strToAbility(spcDataJson["abilities"][0]), strToAbility(spcDataJson["abilities"][1]) };

    m_spcData = SpcData {
        .name = spcDataJson["name"],
        .isSingleType = isSingleType,
        .hasSingleAbility = hasSingleAbility,
        .types = types,
        .baseStats = Stats {0}, // TODO: Load and use these (probably used for generating wild pkmn)
        .abilities = abilities,
        .hiddenAbility = strToAbility(spcDataJson["hiddenAbility"])
    };
}

void Pokemon::loadEntityJSON(const std::string& filepath) {

    const char* entityJson = readJsonAsset(filepath.c_str());

    if (m_index > 0) { // the player has no dialogue or pre-defined behaviour

        json dialogStrings = json::parse(entityJson)["dialog"];

        for (json::iterator it = dialogStrings.begin(); it != dialogStrings.end(); ++it) {
            m_dialogStrings.emplace(it.key(), it.value());
        }
    }
}

Pokemon::~Pokemon() {}

const std::array<Move, 4>& Pokemon::getMoveset() { return m_moveset; }

const SpcData& Pokemon::getSpcData() { return m_spcData; }
