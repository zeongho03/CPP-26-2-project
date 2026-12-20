#pragma once
#include <string>
#include <vector>
#include "Pokemon_classes.h"

using namespace std;
void configurePartyFromPC(const vector<PokemonInstance>& pcBox, vector<PokemonInstance>& activeParty);

// 맵에 배치할 야생 포켓몬 스폰 정보
struct WildSpawnPoint {
    int row;
    int col;
    string pokemonName;
    int level;
};

void onReachWildPokemonTile(vector<PokemonInstance>& playerParty, vector<PokemonInstance>& pcBox, const PokemonInstance& wildPokemon);
void checkWildEncounters(int curRow, int curCol,
                         const vector<WildSpawnPoint>& spawnPoints,
                         vector<PokemonInstance>& playerParty,
                         vector<PokemonInstance>& pcBox);

void startNpcThreeVsThreeBattle(vector<PokemonInstance>& playerParty, vector<PokemonInstance>& npcParty);