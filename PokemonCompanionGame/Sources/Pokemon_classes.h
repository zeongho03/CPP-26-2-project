#pragma once
#include <iostream>
#include <vector>
#include <string>
#include "Skill_manage.h"

struct PokemonData {
    std::string name;                 
    std::vector<std::string> types;        
    int baseHp;                  
    int baseAtk;                 
    int baseDef;                 
    int baseSpd;
    
    int evolveLevel = 0;        // 0이면 진화 없음
    std::string evolveToName;   // 다음 진화체 이름
    bool evolved = false;       // 이미 진화했는지 여부
};

PokemonData getPokemonMasterData(const std::string& name);

//포켓몬 개체 공통 클래스
class PokemonInstance {
private:
    PokemonData baseData;            
    std::vector<std::string> learnableSkills;  // 전체 습득 가능 기술 풀

public:
    int level;
    int exp;
    int currentHp;
    Skill skillSet[4]; // 현재 장착 중인 스킬 4슬롯

    const std::string& getName() const { return baseData.name; }
    const std::vector<std::string>& getTypes() const { return baseData.types; }
    int getMaxHp() const { return baseData.baseHp; }
    int getAtk() const { return baseData.baseAtk; }
    int getDef() const { return baseData.baseDef; }
    int getSpd() const { return baseData.baseSpd; }
    int getLevel() const { return level; }

    //// [요구사항 (8)] HP 0 여부 확인 (파티 편성은 가능하되, 배틀 출전/교체 불가 판정용)
    bool isFainted() const { return currentHp <= 0; }
    
    // [요구사항 (7)++ 추가] 회복장치 사용 시 HP 및 장착 스킬 PP 전부 회복
    void restoreAllHpAndPp() {
        currentHp = baseData.baseHp;
        for (int i = 0; i < 4; ++i) {
            if (!skillSet[i].name.empty()) {
                Skill master = getSkillData(skillSet[i].name);
                skillSet[i].pp = master.pp;
            }
        }
    }

    // 1레벨 업당 HP +5, 공/방/스피드 +2 고정 상승
    void applyLevelUpGrowth(int levelsGained);
    bool canEvolve() const;
    
    // 진화 적용 후 "이전이름은(는) 다음이름(이)가 되었다!\n" 반환
    std::string evolve() {
        if (!canEvolve()) return "";

        std::string beforeName = baseData.name;
        baseData.name = baseData.evolveToName;
        baseData.evolved = true;
        baseData.evolveToName.clear();
        baseData.evolveLevel = 0;

        // 진화체 마스터 데이터가 있다면 타입/기술풀도 여기서 갱신 가능
        if (currentHp > baseData.baseHp) {
            currentHp = baseData.baseHp;
        }
        return beforeName + "은(는) " + baseData.name + "(이)가 되었다!\n";
    }

    // 생성자 선언
    PokemonInstance(std::string pokemonName, int startLevel);

    // 상태 출력 함수 선언
    void showStatus() const;

    // 스킬 장착 관리 메뉴 함수 선언
    void changeSkillMenu();
};

// [요구사항 (1)+(8)] PC에서 최대 3마리를 골라 배틀용 파티(activeParty)로 편성/수정
// HP가 0인 포켓몬도 파티에 넣을 수는 있으나, 배틀 출전/교체 시에는 제외됨
void configurePartyFromPC(const std::vector<PokemonInstance>& pcBox, std::vector<PokemonInstance>& activeParty);