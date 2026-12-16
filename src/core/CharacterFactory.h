#pragma once

#include "NPC.h"
#include "GameEnums.h"

#include <memory>

// Фабричная функция: по типу персонажа возвращает готовый объект
// через общий базовый тип. Если тип неизвестен — вернёт nullptr.
std::unique_ptr<NPC> CreateCharacter(PlayerClass type);