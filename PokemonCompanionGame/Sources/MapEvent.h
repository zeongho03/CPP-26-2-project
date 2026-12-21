#pragma once
#include <string>
#include <vector>
#include "Map.h"
#include "Pokemon_classes.h"

using namespace std;
void configurePartyFromPC(const vector<PokemonInstance>& pcBox, vector<PokemonInstance>& activeParty);

// 맵에 배치할 야생 포켓몬 스폰 정보
struct WildSpawnPoint {
    int row;
    int col;
    string pokemonName;
    int level;
    bool captured = false; // true면 맵에서 이벤트 소멸
};

//배틀 승리시 pc, 파티의 포켓몬들 레벨업
void applyWildVictoryLevelUp(std::vector<PokemonInstance>& playerParty,std::vector<PokemonInstance>& pcBox, int partyLevelGain = 5, int pcLevelGain = 3);

bool onReachWildPokemonTile(vector<PokemonInstance>& playerParty, vector<PokemonInstance>& pcBox, const PokemonInstance& wildPokemon);
void checkWildEncounters(MapData& gameMap, int curRow, int curCol,
                         vector<WildSpawnPoint>& spawnPoints,
                         vector<PokemonInstance>& playerParty,
                         vector<PokemonInstance>& pcBox);

bool runBossBattle3v3(std::vector<PokemonInstance>& playerParty, std::vector<PokemonInstance>& pcBox);

void healPlayerPartyFull(std::vector<PokemonInstance>& playerParty);

void checkHealStationEncounter(int curRow, int curCol,
                               int healRow, int healCol,
                               std::vector<PokemonInstance>& playerParty);

bool checkBossEncounter(int curRow, int curCol,
                        int bossRow, int bossCol,
                        std::vector<PokemonInstance>& playerParty,
                        std::vector<PokemonInstance>& pcBox);