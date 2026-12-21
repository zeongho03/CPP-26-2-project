#include <cstdlib>
#include <algorithm>
#include "pokemon_classes.h"
#include "Skill_manage.h"

using namespace std;

// 추가 필요
PokemonData getPokemonMasterData(const string &name)
{
    // 전기 계열
    if (name == "피카츄")
        return PokemonData{"피카츄", {"전기"}, 40, 55, 30, 90, 20, "라이츄", false};
    if (name == "라이츄")
        return PokemonData{"라이츄", {"전기"}, 60, 90, 55, 110, 0, "", true};

    // 물 계열
    if (name == "꼬부기")
        return PokemonData{"꼬부기", {"물"}, 44, 48, 65, 43, 20, "어니부기", false};
    if (name == "어니부기")
        return PokemonData{"어니부기", {"물"}, 59, 63, 80, 58, 35, "거북왕", false};
    if (name == "거북왕")
        return PokemonData{"거북왕", {"물"}, 79, 83, 100, 78, 0, "", true};
    if (name == "잉어킹")
        return PokemonData{"잉어킹", {"물"}, 20, 10, 55, 80, 20, "갸라도스", false};
    if (name == "갸라도스")
        return PokemonData{"갸라도스", {"물"}, 95, 125, 79, 81, 0, "", true};

    // 불꽃 계열
    if (name == "파이리")
        return PokemonData{"파이리", {"불꽃"}, 39, 52, 43, 65, 20, "리자드", false};
    if (name == "리자드")
        return PokemonData{"리자드", {"불꽃"}, 58, 64, 58, 80, 35, "리자몽", false};
    if (name == "리자몽")
        return PokemonData{"리자몽", {"불꽃", "비행"}, 78, 84, 78, 100, 0, "", true};

    // 노말 / 땅 계열
    if (name == "깜지곰")
        return PokemonData{"깜지곰", {"노말"}, 25, 45, 52, 45, 20, "링곰", false};
    if (name == "링곰")
        return PokemonData{"링곰", {"노말"}, 90, 130, 75, 55, 0, "", true};

    // 에스퍼 / 페어리 계열
    if (name == "랄토스")
        return PokemonData{"랄토스", {"에스퍼", "페어리"}, 28, 25, 25, 40, 20, "킬리아", false};
    if (name == "킬리아")
        return PokemonData{"킬리아", {"에스퍼", "페어리"}, 38, 35, 35, 50, 35, "가디안", false};
    if (name == "가디안")
        return PokemonData{"가디안", {"에스퍼", "페어리"}, 68, 65, 65, 80, 0, "", true};

    // 풀 계열
    if (name == "해너츠")
        return PokemonData{"해너츠", {"풀"}, 30, 30, 30, 30, 20, "해루미", false};
    if (name == "해루미")
        return PokemonData{"해루미", {"풀"}, 75, 75, 55, 30, 0, "", true};

    //드래곤 계열
    if (name == "딥상어동")
        return PokemonData{"딥상어동", {"드래곤", "땅"}, 58, 70, 45, 42, 20, "한바이트", false};
    if (name == "한바이트")
        return PokemonData{"한바이트", {"드래곤", "땅"}, 68, 90, 65, 82, 35, "한카리아스", false};
    if (name == "한카리아스")
        return PokemonData{"한카리아스", {"드래곤", "땅"}, 108, 130, 95, 102, 0, "", true};

    //얼음 계열
    if (name == "꾸꾸리")
        return PokemonData{"꾸꾸리", {"얼음", "땅"}, 45, 50, 40, 50, 20, "메꾸리", false};
    if (name == "메꾸리")
        return PokemonData{"메꾸리", {"얼음", "땅"}, 70, 100, 80, 50, 35, "맘모꾸리", false};
    if (name == "맘모꾸리")
        return PokemonData{"맘모꾸리", {"얼음", "땅"}, 110, 130, 80, 80, 0, "", true};

    
    //보스파티
    if (name == "메타그로스")
        return PokemonData{"메타그로스", {"강철", "에스퍼"}, 340, 135, 130, 70, 0, "", true};
    if (name == "윈디")
        return PokemonData{"윈디", {"불꽃"}, 300, 110, 80, 95, 0, "", true};
    if (name == "킹드라")
        return PokemonData{"킹드라", {"물", "드래곤"}, 275, 95, 95, 85, 0, "", true};

    return PokemonData{name, {"노말"}, 25, 10, 10, 10, 0, "", true};
}

// 1레벨 업당 HP +5, 공/방/스피드 +2 고정 상승
void PokemonInstance::applyLevelUpGrowth(int levelsGained)
{
    if (levelsGained <= 0)
        return;
    level += levelsGained;

    int hpGain = 5 * levelsGained;
    int statGain = 2 * levelsGained;

    baseData.baseHp += hpGain;
    baseData.baseAtk += statGain;
    baseData.baseDef += statGain;
    baseData.baseSpd += statGain;

    currentHp += hpGain;
    if (currentHp > getMaxHp())
    {
        currentHp = getMaxHp();
    }
}

bool PokemonInstance::canEvolve() const {
        return !baseData.evolved &&
               baseData.evolveLevel > 0 &&
               !baseData.evolveToName.empty() &&
               level >= baseData.evolveLevel;
    }

//진화 관리
std::string PokemonInstance::evolve() {
    if (!canEvolve()) return "";

    std::string beforeName = baseData.name;
    std::string nextName = baseData.evolveToName;

    // 1. 진화체 마스터 데이터 조회(프로젝트의 실제 조회 함수로 연결)
    PokemonData nextData = getPokemonMasterData(nextName); // 기존 DB/테이블 함수

    // 2. 이름·타입·다음 진화 체인 갱신 (성장 누적 스탯 baseHp/Atk/Def/Spd는 유지)
    baseData.name = nextName;
    baseData.types = nextData.types;
    baseData.evolveLevel = nextData.evolveLevel;
    baseData.evolveToName = nextData.evolveToName;
    baseData.evolved = (nextData.evolveToName.empty() || nextData.evolveLevel <= 0);

    // 3. 습득 가능 스킬풀 연동 (기존 풀을 유지하면서 새 스킬만 중복 없이 합치기)
    std::vector<std::string> nextPool = getLearnableSkills(nextName); // 없으면 nextData 기반 헬퍼로 대체
    for (const auto& skillName : nextPool) {
        if (std::find(learnableSkills.begin(), learnableSkills.end(), skillName) == learnableSkills.end()) {
            learnableSkills.push_back(skillName);
        }
    }

    // 4. 현재 장착 중인 skillSet[4]의 PP가 새 마스터 기준을 넘지 않도록 정리
    for (int i = 0; i < 4; ++i) {
        if (!skillSet[i].name.empty()) {
            Skill master = getSkillData(skillSet[i].name);
            if (skillSet[i].pp > master.pp) {
                skillSet[i].pp = master.pp;
            }
        }
    }

    // 5. HP 상한 동기화
    if (currentHp > baseData.baseHp) {
        currentHp = baseData.baseHp;
    }

    return beforeName + "은(는) " + baseData.name + "(이)가 되었다!\n";
}

PokemonInstance::PokemonInstance(string pokemonName, int startLevel)
{
    baseData = getPokemonMasterData(pokemonName);
    level = startLevel;
    exp = 0;
    currentHp = baseData.baseHp;

    // 전체 스킬 풀 가져오기
    learnableSkills = getLearnableSkills(pokemonName);

    // 초기 장착 스킬 설정 (처음엔 빈 슬롯으로 두고 시작하거나 기본 장착)
    for (int i = 0; i < 4; i++)
    {
        if (i < learnableSkills.size() && i < 2)
        {
            skillSet[i] = getSkillData(learnableSkills[i]);
        }
        else
        {
            skillSet[i] = {"", "", "", 0, 0, 0, 0};
        }
    }
}
// 상태 출력 함수 선언
void PokemonInstance::showStatus() const
{
    cout << "========================================\n";
    cout << " [포켓몬 정보] " << baseData.name << " (Lv." << level << ")\n";
    cout << " 타입: ";
    for (const auto &t : baseData.types)
        cout << t << " ";
    cout << "\n HP: " << currentHp << " / " << baseData.baseHp << "\n";

    cout << " [장착 스킬셋]\n";
    for (int i = 0; i < 4; i++)
    {
        if (!skillSet[i].name.empty())
        {
            cout << "   슬롯 [" << i + 1 << "] " << skillSet[i].name << "\n";
        }
        else
        {
            cout << "   슬롯 [" << i + 1 << "] (비어있음)\n";
        }
    }
    cout << "========================================\n";
}

// 유저가 리스트를 보고 직접 골라서 장착하는 핵심 함수
void PokemonInstance::changeSkillMenu()
{
    system("cls"); // 화면 정리 (Windows 기준)
    cout << "=== " << baseData.name << " 스킬 장착 관리 ===\n";
    cout << "현재 장착된 스킬:\n";
    for (int i = 0; i < 4; i++)
    {
        cout << i + 1 << ". " << (skillSet[i].name.empty() ? "(비어있음)" : skillSet[i].name) << "\n";
    }
    cout << "----------------------------------------\n";

    // 1. 이 포켓몬이 배울 수 있는 전체 스킬 풀 출력
    cout << "[" << baseData.name << "가 배울 수 있는 전체 기술 목록]\n";
    for (size_t i = 0; i < learnableSkills.size(); i++)
    {
        cout << i + 1 << ". " << learnableSkills[i] << "\n";
    }
    cout << "----------------------------------------\n";

    // 2. 바꿀 슬롯 선택 (1~4)
    int slotChoice;
    cout << "변경할 스킬 슬롯 번호를 선택하세요 (1~4, 취소는 0): ";
    cin >> slotChoice;
    if (slotChoice < 1 || slotChoice > 4)
        return;

    // 3. 배울 스킬 번호 선택
    int skillChoice;
    cout << "장착할 기술의 번호를 선택하세요: ";
    cin >> skillChoice;

    if (skillChoice < 1 || skillChoice > (int)learnableSkills.size())
    {
        cout << "잘못된 번호입니다.\n";
        return;
    }

    // 선택한 스킬 이름 가져오기
    string selectedSkillName = learnableSkills[skillChoice - 1];

    // 4. 중복 장착 검사 (이미 장착된 기술인지 확인)
    for (int i = 0; i < 4; i++)
    {
        if (skillSet[i].name == selectedSkillName)
        {
            cout << "이미 장착되어 있는 기술입니다!\n";
            return;
        }
    }

    // 5. 최종 장착 처리 (위력과 타입은 임시 데이터 부여, 추후 스킬 데이터베이스에서 상세 값 연동 가능)
    skillSet[slotChoice - 1] = {selectedSkillName, "속성", "", 60, 20, 0, 0};
    cout << "성공적으로 [" << selectedSkillName << "]을(를) " << slotChoice << "번 슬롯에 장착했습니다!\n";
};

void PokemonInstance::setTemporaryLevel(int targetLevel) {
    if (targetLevel < 1) targetLevel = 1;

    if (level < targetLevel) {
        applyLevelUpGrowth(targetLevel - level);
        return;
    }

    if (level > targetLevel) {
        int diff = level - targetLevel;
        level = targetLevel;
        baseData.baseHp  = std::max(1, baseData.baseHp  - 5 * diff);
        baseData.baseAtk = std::max(1, baseData.baseAtk - 2 * diff);
        baseData.baseDef = std::max(1, baseData.baseDef - 2 * diff);
        baseData.baseSpd = std::max(1, baseData.baseSpd - 2 * diff);
        if (currentHp > getMaxHp()) {
            currentHp = getMaxHp();
        }
    }
}