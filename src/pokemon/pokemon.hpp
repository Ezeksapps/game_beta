#pragma once

#include "../entity/entity.hpp"
#include "pokemon_common.h"
#include "pokemon_utils.hpp"
#include "pokemon_common.hpp"
#include <array>

#include "json.hpp"

using json = nlohmann::json;

class Pokemon : public Entity {

public:

    // NOTE: External code should only use the two-param constructor, it will automatically load the spcDataJson and call the main constructor
    Pokemon(const PokemonDesc& desc, const int& index);
    // main constructor
    Pokemon(const PokemonDesc& desc, const json spcDataJson, const int& index);

    ~Pokemon();

    void loadEntityJSON(const std::string& filepath) override;

    const std::array<Move, 4>& getMoveset();
    const SpcData& getSpcData();

    int m_level;
    Stats m_stats;
    std::string m_name;

    // The HP value in stats is the max HP, this is the Pokemon's actual HP
    int m_hp;

    // status conditions will persist outside of battle
    StatusCondition m_statusCondition;

private:

    SpcData m_spcData;
    std::string m_spcname;

    IVs    m_IVs;
    Nature m_nature;

    // move limit will be adjustable later
    std::array<Move, 4> m_moveset;

    std::array<Ability, 2> m_abilities;
    Ability                m_hiddenAbility = ABILITY_NONE;
};
