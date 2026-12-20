#include <vector>
#include "Map.h"
#include "Pokemon_classes.h"

// 플레이 화면/ESC 메뉴에서 진입하는 UI 모음

//PC UI
void openPcUI(MapData& gameMap,
              int playerX,
              int playerY,
              std::vector<PokemonInstance>& pcBox,
              std::vector<PokemonInstance>& activeParty);
//파티 UI
void openPartyUI(MapData& gameMap,
                 int playerX,
                 int playerY,
                 std::vector<PokemonInstance>& pcBox,
                 std::vector<PokemonInstance>& activeParty);
//스킬 장착 수정 UI
void openSkillEquipUI(std::vector<PokemonInstance>& activeParty,
                      int initialPokemonIdx = -1);