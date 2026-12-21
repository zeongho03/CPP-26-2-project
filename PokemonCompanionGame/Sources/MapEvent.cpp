#include <iostream>
#include <vector>
#include <string>
#include "Map.h"
#include "Pokemon_classes.h"
#include "BattleLogic.h"
#include "MapEvent.h"
#include "Skill_manage.h"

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

namespace {
int resolveMaxPp(const Skill& skill) {
    if (skill.name.empty()) return 0;
    Skill master = getSkillData(skill.name);
    return (master.pp > 0) ? master.pp : std::max(skill.pp, 0);
}
} // namespace

void healPlayerPartyFull(std::vector<PokemonInstance>& playerParty) {
    for (auto& mon : playerParty) {
        mon.currentHp = mon.getMaxHp();
        for (int s = 0; s < 4; ++s) {
            if (!mon.skillSet[s].name.empty()) {
                mon.skillSet[s].pp = resolveMaxPp(mon.skillSet[s]);
            }
        }
    }
}

void checkHealStationEncounter(int curRow, int curCol,
                               int healRow, int healCol,
                               std::vector<PokemonInstance>& playerParty) {
    if (curRow != healRow || curCol != healCol) {
        return;
    }

    char choice = 'n';
    std::cout << "\n파티의 포켓몬들을 모두 회복하시겠습니까? [y/n]: ";
    std::cin >> choice;

    if (choice == 'y' || choice == 'Y') {
        healPlayerPartyFull(playerParty);
        std::cout << "[회복 완료] 파티 포켓몬의 HP와 장착 스킬 PP가 모두 회복되었습니다!\n";
        system("pause");
    }
    // 'n' 또는 그 외 입력 시 아무 이벤트 없이 복귀
}

//ㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡ
//보스전
namespace {

Skill resolveBossSkill(const std::string& skillName, const std::string& fallbackType) {
    Skill sk = getSkillData(skillName);
    if (sk.name.empty() || sk.name == "알수없음") {
        sk = Skill{skillName, fallbackType, "physical", 80, 15, 0, 0};
    }
    return sk;
}

PokemonInstance makeBossPokemon(const std::string& name,
                                const std::array<std::pair<std::string, std::string>, 4>& moves) {
    PokemonInstance mon(name, 50);
    for (int i = 0; i < 4; ++i) {
        mon.skillSet[i] = resolveBossSkill(moves[i].first, moves[i].second);
    }
    mon.currentHp = mon.getMaxHp();
    return mon;
}

std::vector<PokemonInstance> createBossParty() {
    std::vector<PokemonInstance> bossParty;

    bossParty.push_back(makeBossPokemon("윈디", {
        std::make_pair("플레어드라이브", "불꽃"),
        std::make_pair("신속", "노말"),
        std::make_pair("인파이트", "격투"),
        std::make_pair("번개엄니", "전기")
    }));

    bossParty.push_back(makeBossPokemon("킹드라", {
        std::make_pair("용성군", "드래곤"),
        std::make_pair("파도타기", "물"),
        std::make_pair("냉동빔", "얼음"),
        std::make_pair("깨트리기", "격투")
    }));

    bossParty.push_back(makeBossPokemon("메타그로스", {
        std::make_pair("코멧펀치", "강철"),
        std::make_pair("지진", "땅"),
        std::make_pair("불릿펀치", "강철"),
        std::make_pair("사념의 박치기", "에스퍼")
    }));

    return bossParty;
}

void applyTemporaryLevel50(std::vector<PokemonInstance>& party) {
    for (auto& mon : party) {
        mon.setTemporaryLevel(50);
        mon.currentHp = mon.getMaxHp();
        for (int s = 0; s < 4; ++s) {
            if (!mon.skillSet[s].name.empty()) {
                Skill master = getSkillData(mon.skillSet[s].name);
                if (!master.name.empty() && master.name != "알수없음" && master.pp > 0) 
                    mon.skillSet[s].pp = master.pp;
            }
        }
    }
}

} // namespace

bool runBossBattle3v3(std::vector<PokemonInstance>& playerParty,
                      std::vector<PokemonInstance>& pcBox) {
    if (playerParty.empty()) {
        std::cout << "파티에 보스전에 나갈 포켓몬이 없습니다!\n";
        system("pause");
        return false;
    }

    // 1. 전투 전 파티 상태 백업(레벨/스탯/HP/PP 임시 보정 원복용)
    std::vector<PokemonInstance> snapshot = playerParty;

    // 2. 플레이어 파티 Lv.50 임시 보정
    applyTemporaryLevel50(playerParty);

    // 3. 보스 3마리 구성 및 배틀 실행
    std::vector<PokemonInstance> bossParty = createBossParty();
    bool captured = false;
    bool wonBattle = false;

    BattleSystem battle(&playerParty, &bossParty, false);
    battle.startBattle(&pcBox, &captured, &wonBattle);

    // 4. 원래 파티 상태 복원
    playerParty = snapshot;

    if (!wonBattle) {
        std::cout << "\n좀 더 연습해서 오라고. 하하\n";
        system("pause");
        return false;
    }

    return true;
}

bool checkBossEncounter(int curRow, int curCol,
                        int bossRow, int bossCol,
                        std::vector<PokemonInstance>& playerParty,
                        std::vector<PokemonInstance>& pcBox) {
    if (curRow != bossRow || curCol != bossCol) {
        return false;
    }

    char choice = 'n';
    std::cout << "\n준비됐나, 애송이?\n [보스전] 도전하시겠습니까? [y/n]: ";
    std::cin >> choice;

    if (choice != 'y' && choice != 'Y') {
        return false;
    }

    return runBossBattle3v3(playerParty, pcBox);
}