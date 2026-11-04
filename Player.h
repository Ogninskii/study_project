#pragma once

#include "NPC.h"
#include "GameEnums.h"

#include <memory>

class Player
{
private:
    std::unique_ptr<NPC> currentCharacter{nullptr};

    CharacterType selectedCharacter{CharacterType::Warrior};
    WeaponQuality selectedQuality{WeaponQuality::Common};

    bool characterSelected{false};
    bool qualitySelected{false};

public:
    void Create(std::unique_ptr<NPC> character);
    void CreateCharacter();

    void SelectCharacter();
    void SelectWeaponQuality();
};