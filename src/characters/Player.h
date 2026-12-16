#pragma once

#include "NPC.h"
#include "GameEnums.h"

#include <memory>

class Player
{
private:
    std::unique_ptr<NPC> currentCharacter{nullptr};

    PlayerClass selectedCharacter{PlayerClass::Warrior};
    WeaponQuality selectedQuality{WeaponQuality::Common};

    bool characterSelected{false};
    bool qualitySelected{false};

public:
    NPC* GetCurrentCharacter() const { return currentCharacter.get(); }
    bool HasCharacter() const { return currentCharacter != nullptr; }
    
    void Create(std::unique_ptr<NPC> character);
    void CreatePlayerCharacter();

    void SelectCharacter();
    void SelectWeaponQuality();
};