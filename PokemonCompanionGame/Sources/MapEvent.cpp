#include <iostream>
#include <vector>
#include <string>
#include "Map.h"
#include "Pokemon_classes.h"
#include "BattleLogic.h"
#include "MapEvent.h"

using namespace std;

// [요구사항 (1), (8)] PC에서 최대 3마리 선택해 배틀용 파티(activeParty) 구성
void configurePartyFromPC(const vector<PokemonInstance> &pcBox, vector<PokemonInstance> &activeParty)
{
    if (pcBox.empty())
    {
        cout << "PC에 저장된 포켓몬이 없습니다.\n";
        return;
    }

    vector<PokemonInstance> newParty;
    cout << "\n=== PC 포켓몬 -> 배틀 파티 편성 (최대 3마리) ===\n";
    for (size_t i = 0; i < pcBox.size(); ++i)
    {
        cout << i + 1 << ". " << pcBox[i].getName()
             << " (Lv." << pcBox[i].level
             << ", HP " << pcBox[i].currentHp << "/" << pcBox[i].getMaxHp() << ")"
             << (pcBox[i].isFainted() ? " [HP 0 - 편성 가능/출전 불가]" : "") << "\n";
    }

    while (newParty.size() < 3)
    {
        int pick = 0;
        cout << "파티에 추가할 PC 번호 (완료/종료 0, 현재 " << newParty.size() << "/3): ";
        cin >> pick;
        if (pick == 0)
            break;
        if (pick < 1 || pick > static_cast<int>(pcBox.size()))
        {
            cout << "잘못된 번호입니다.\n";
            continue;
        }
        // [요구사항 (8)] HP 0인 포켓몬도 파티 추가 자체는 허용
        newParty.push_back(pcBox[pick - 1]);
        cout << "[" << pcBox[pick - 1].getName() << "]을(를) 파티에 추가했습니다.\n";
    }

    if (!newParty.empty())
    {
        activeParty = newParty;
        cout << "배틀 파티 편성이 완료되었습니다 (" << activeParty.size() << "마리).\n";
    }
}
// ㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡ

void applyWildVictoryLevelUp(std::vector<PokemonInstance> &playerParty, std::vector<PokemonInstance> &pcBox, int partyLevelGain, int pcLevelGain)
{
    for (auto &mon : playerParty)
    {
        mon.applyLevelUpGrowth(partyLevelGain);
    }
    for (auto &mon : pcBox)
    {
        mon.applyLevelUpGrowth(pcLevelGain);
    }

    std::cout << "[DEBUG] party[0] lv=" << playerParty[0].getLevel()
              << ", maxHp=" << playerParty[0].getMaxHp() << "\n";
}

// [요구사항 1, (9), (10)] 야생 포켓몬 이벤트 좌표 도달 시 처리
bool onReachWildPokemonTile(vector<PokemonInstance> &playerParty, vector<PokemonInstance> &pcBox, const PokemonInstance &wildPokemon)
{
    char choice = 'n';
    cout << "\n야생 포켓몬이 출현했다! 싸우시겠습니까? [y/n]: ";
    cin >> choice;

    // [요구사항 1] n 선택 시 배틀 이벤트 미발생 -> WASD 이동 루프로 복귀
    if (choice != 'y' && choice != 'Y')
    {
        return false;
    }

    // [요구사항 (9)] 파티 포켓몬 전부 HP가 0이면 배틀 시작 X
    bool allFainted = true;
    for (const auto &mon : playerParty)
    {
        if (!mon.isFainted())
        {
            allFainted = false;
            break;
        }
    }
    if (allFainted)
    {
        cout << "배틀 가능한 포켓몬이 없습니다!\n";
        return false;
    }

    // [요구사항 1, (10)] y 선택 시 야생 1마리 파티를 구성해 동일 BattleSystem 실행
    vector<PokemonInstance> wildParty;
    wildParty.push_back(wildPokemon);

    bool captured = false;
    bool wonBattle = false;
    BattleSystem battle(&playerParty, &wildParty, true);
    battle.startBattle(&pcBox, &captured, &wonBattle);

    // 포획이 아니고, 전멸(패배)도 아니면 승리로 처리 (도망 처리가 따로 있다면 제외 조건 추가)
    bool anyAlive = false;
    for (const auto &mon : playerParty)
    {
        if (!mon.isFainted())
        {
            anyAlive = true;
            break;
        }
    }
    if (wonBattle)
    {
        applyWildVictoryLevelUp(playerParty, pcBox, 5, 3);
    }
    return captured;
}

// 좌표 검색만 수행한 뒤 위 함수로 넘김 (중복 제거)
void checkWildEncounters(MapData &gameMap, int curRow, int curCol,
                         vector<WildSpawnPoint> &spawnPoints,
                         vector<PokemonInstance> &playerParty,
                         vector<PokemonInstance> &pcBox)
{
    for (size_t i = 0; i < spawnPoints.size(); ++i)
    {
        if (!spawnPoints[i].captured && spawnPoints[i].row == curRow && spawnPoints[i].col == curCol)
        {
            PokemonInstance spawned(spawnPoints[i].pokemonName, spawnPoints[i].level);
            bool captured = onReachWildPokemonTile(playerParty, pcBox, spawned);
            if (captured)
            {
                spawnPoints[i].captured = true; // 해당 위치 이벤트 재발생 방지
            }
            break;
        }
    }
}

// [요구사항 (10)++ 추가] NPC 3:3 배틀 호출 예시 (동일 BattleSystem 사용)
void startNpcThreeVsThreeBattle(vector<PokemonInstance> &playerParty, vector<PokemonInstance> &npcParty)
{
    BattleSystem battle(&playerParty, &npcParty, false);
    battle.startBattle(nullptr);
}