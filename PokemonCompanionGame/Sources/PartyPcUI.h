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
void openSkillEquipUI(std::vector<PokemonInstance>& activeParty,int initialPokemonIdx = -1);

struct EvolutionUiState {
    bool hasPrompt = false;
    std::string resultMessage;
};

void refreshEvolutionPrompt(const std::vector<PokemonInstance>& party,
                            const std::vector<PokemonInstance>& pcBox,
                            EvolutionUiState& uiState);

bool handleEvolutionKeyInUi(char key,
                            std::vector<PokemonInstance>& party,
                            std::vector<PokemonInstance>& pcBox,
                            EvolutionUiState& uiState);

void renderEvolutionFooter(const EvolutionUiState& uiState);