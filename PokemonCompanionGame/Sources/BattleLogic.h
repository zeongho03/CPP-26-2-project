#pragma once
#include <iostream>
#include <iomanip>
#include <vector>
#include <string>
#include <cstdlib>
#include <algorithm>
#include "Pokemon_classes.h"
#include "Skill_manage.h"
#include "pokemon_pixelArt.h"

using namespace std;

// [요구사항 (2)] 포켓몬 개체별 전투 중 능력치 랭크 (-6 ~ +6)
struct StatRanks {
    int atk = 0;
    int def = 0;
    int spd = 0;

    void reset() {
        atk = def = spd = 0;
    }
};

class BattleSystem {
private:
    // [요구사항 (10)] 야생 1마리 배틀과 NPC 3:3 배틀을 모두 수용하기 위해 파티 벡터 참조 사용
    vector<PokemonInstance>* playerParty;
    vector<PokemonInstance>* enemyParty;
    bool isWildBattle; // true: 야생 포켓몬 배틀(포획 가능), false: NPC 배틀(포획 불가)

    int playerActiveIdx;
    int enemyActiveIdx;
    int turnCount;
    bool showSkillMenu = false; // 1번(싸운다) 선택 시 좌측 하단 2x2 커맨드를 스킬1~4로 전환

    StatRanks playerRanks;
    StatRanks enemyRanks;
    vector<string> battleLogs;

    // [요구사항 (10)++ 추가] 배틀 시작 전 파티 내 HP > 0인 첫 번째 포켓몬 인덱스 탐색
    int findFirstHealthyIndex(const vector<PokemonInstance>& party) const;

    // [요구사항 (8), (10)] 현재 출전 포켓몬 기절 시 다음 출전 가능 포켓몬 자동/수동 교체
    bool handleFaintedActive(bool isPlayerSide);

    // 2번 선택 시 별도 파티 포켓몬 선택 UI 출력 및 교체
    // [요구사항 (8)] 배틀 중 수동 포켓몬 교체 (HP 0인 포켓몬 선택 불가)
    bool switchPlayerPokemonMenu();

    // [요구사항 (2)] 랭크 배율 계산 (-6 ~ +6)
    double getStatMultiplier(int rank) const;

    // [요구사항 (2)] 랭크 변화 적용
    void applyStatChange(int statType, int value, bool targetIsPlayer);

    // [요구사항 (3)] 타입 상성 배율 계산
    double getTypeEffectiveness(const string& moveType, const vector<string>& defenderTypes) const;

    // [요구사항 (4)] 공식 기반 데미지 계산식 (위력, 공/방, 랭크 보정, 자속, 상성, 난수)
    int calculateDamage(const PokemonInstance& attacker, const PokemonInstance& defender, const Skill& skill, bool isPlayerAttacker);

    // [요구사항 (2), (3), (4)++ 추가] 기술 실행 (물리/특수 공격, 버프, 회복)
    void executeSkill(PokemonInstance& attacker, PokemonInstance& defender, int skillIndex, bool isPlayerAttacker, bool& battleEnded, bool& playerWon);

    // [요구사항 (5)] 도망가기 확인 ("도망가시겠습니까? [y/n]")
    bool confirmAndTryEscape();

    // 3번 선택 시 포획 확인 로그 출력 및 포획 시도
    // [요구사항 (6)] 포획 시도: ((전체hp - 현재hp) / 전체hp) 비율 기반 확률 계산
    bool tryCaptureWildPokemon(vector<PokemonInstance>* pcBox);

    // [요구사항 (7)] 배틀 종료 시 랭크 초기화 (HP/PP는 깎인 상태 그대로 유지)
    void finalizeBattle();

    void addLog(const string& msg);
    void renderBattleUI() const;

public:
    // [요구사항 (10)] 단일 야생 포켓몬 또는 다수 NPC 포켓몬과 동일한 인터페이스로 생성
    BattleSystem(vector<PokemonInstance>* playerTeam, vector<PokemonInstance>* enemyTeam, bool wildBattle = true);

    // [요구사항 (7), (9), (10)] 배틀 실행 (반환값: true = 승리/포획/도망 종료, false = 전멸 패배 또는 시작 불가)
    bool startBattle(vector<PokemonInstance>* pcBoxPtr = nullptr, bool* capturedOut = nullptr, bool* wonOut = nullptr);
};