#include "BattleLogic.h"
#include "Pokemon_classes.h"
#include "pokemon_pixelArt.h"

static int getConsoleDisplayWidth(const string &str)
{
    int width = 0;
    for (size_t i = 0; i < str.size();)
    {
        unsigned char c = static_cast<unsigned char>(str[i]);
        if (c < 0x80)
        {
            width += 1;
            i += 1;
        }
        else if ((c & 0xE0) == 0xC0)
        {
            width += 2;
            i += 2;
        }
        else if ((c & 0xF0) == 0xE0)
        {
            width += 2;
            i += 3;
        }
        else
        {
            width += 2;
            i += 4;
        }
    }
    return width;
}

// 픽셀아트 줄을 제외한 일반 텍스트 줄의 화면 폭을 맞추는 헬퍼 2, 3
static string padRightDisplay(const string &text, int targetWidth)
{
    int w = getConsoleDisplayWidth(text);
    return text + string(max(0, targetWidth - w), ' ');
}
static string padLeftDisplay(const string &text, int targetWidth)
{
    int w = getConsoleDisplayWidth(text);
    return string(max(0, targetWidth - w), ' ') + text;
}
//ㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡ
BattleSystem::BattleSystem(vector<PokemonInstance> *playerTeam, vector<PokemonInstance> *enemyTeam, bool wildBattle)
{
    playerParty = playerTeam;
    enemyParty = enemyTeam;
    isWildBattle = wildBattle;
    playerActiveIdx = -1;
    enemyActiveIdx = -1;
    turnCount = 1;
    // [요구사항 (2), (7)] 배틀 시작 시 랭크 초기화
    playerRanks.reset();
    enemyRanks.reset();
}
//ㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡ
void BattleSystem::addLog(const string &msg)
{
    battleLogs.push_back(msg);
    if (battleLogs.size() > 5)
    {
        battleLogs.erase(battleLogs.begin());
    }
}
//ㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡ
int BattleSystem::findFirstHealthyIndex(const vector<PokemonInstance> &party) const
{
    for (size_t i = 0; i < party.size(); ++i)
    {
        // [요구사항 (8)] HP가 0인 포켓몬은 배틀 출전 대상에서 제외
        if (!party[i].isFainted())
        {
            return static_cast<int>(i);
        }
    }
    return -1;
}
//ㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡ
// [요구사항 (2)] 랭크 보정 배율 계산 (-6 ~ +6)
double BattleSystem::getStatMultiplier(int rank) const
{
    int clamped = max(-6, min(6, rank));
    if (clamped >= 0)
    {
        return (2.0 + clamped) / 2.0;
    }
    else
    {
        return 2.0 / (2.0 - clamped);
    }
}
//ㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡ
// [요구사항 (2), (11)] 랭크 변화 적용
// 공격/특공 통합(1 또는 3 -> atk), 방어/특방 통합(2 또는 4 -> def), 스피드(5 -> spd)
void BattleSystem::applyStatChange(int statType, int value, bool targetIsPlayer)
{
    StatRanks &ranks = targetIsPlayer ? playerRanks : enemyRanks;
    const string &targetName = targetIsPlayer ? (*playerParty)[playerActiveIdx].getName() : (*enemyParty)[enemyActiveIdx].getName();

    string statLabel = "능력치";
    int *targetField = nullptr;

    if (statType == 1 || statType == 3)
    {
        statLabel = "공격";
        targetField = &ranks.atk;
    }
    else if (statType == 2 || statType == 4)
    {
        statLabel = "방어";
        targetField = &ranks.def;
    }
    else if (statType == 5)
    {
        statLabel = "스피드";
        targetField = &ranks.spd;
    }

    if (targetField != nullptr)
    {
        int prev = *targetField;
        *targetField = max(-6, min(6, *targetField + value));
        int diff = *targetField - prev;

        if (diff > 0)
        {
            addLog("[" + targetName + "]의 " + statLabel + " 랭크가 " + to_string(diff) + " 상승!");
        }
        else if (diff < 0)
        {
            addLog("[" + targetName + "]의 " + statLabel + " 랭크가 " + to_string(-diff) + " 하락!");
        }
        else
        {
            addLog("[" + targetName + "]의 " + statLabel + " 랭크는 더 이상 변하지 않는다!");
        }
    }
}
//ㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡ
// [요구사항 (3)] 타입 상성 배율 계산
double BattleSystem::getTypeEffectiveness(const string &moveType, const vector<string> &defenderTypes) const
{
    double totalMult = 1.0;

    for (const auto &defType : defenderTypes)
    {
        double mult = 1.0;

        if (moveType == "전기")
        {
            if (defType == "물" || defType == "비행")
                mult = 2.0;
            else if (defType == "풀" || defType == "전기")
                mult = 0.5;
            else if (defType == "땅")
                mult = 0.0;
        }
        else if (moveType == "물")
        {
            if (defType == "불꽃" || defType == "땅")
                mult = 2.0;
            else if (defType == "물" || defType == "풀")
                mult = 0.5;
        }
        else if (moveType == "불꽃")
        {
            if (defType == "풀" || defType == "얼음" || defType == "강철")
                mult = 2.0;
            else if (defType == "불꽃" || defType == "물")
                mult = 0.5;
        }
        else if (moveType == "풀")
        {
            if (defType == "물" || defType == "땅")
                mult = 2.0;
            else if (defType == "불꽃" || defType == "풀" || defType == "비행" || defType == "고스트")
                mult = 0.5;
        }
        else if (moveType == "에스퍼")
        {
            if (defType == "격투")
                mult = 2.0;
            else if (defType == "에스퍼")
                mult = 0.5;
            else if (defType == "악")
                mult = 0.0;
        }
        else if (moveType == "페어리")
        {
            if (defType == "격투" || defType == "악")
                mult = 2.0;
            else if (defType == "불꽃" || defType == "강철")
                mult = 0.5;
        }
        else if (moveType == "땅")
        {
            if (defType == "불꽃" || defType == "전기" || defType == "강철")
                mult = 2.0;
            else if (defType == "풀")
                mult = 0.5;
            else if (defType == "비행")
                mult = 0.0;
        }
        else if (moveType == "격투")
        {
            if (defType == "노말" || defType == "얼음" || defType == "강철" || defType == "악")
                mult = 2.0;
            else if (defType == "비행" || defType == "에스퍼" || defType == "페어리")
                mult = 0.5;
            else if (defType == "고스트")
                mult = 0.0;
        }
        else if (moveType == "비행")
        {
            if (defType == "풀" || defType == "격투")
                mult = 2.0;
            else if (defType == "전기" || defType == "강철")
                mult = 0.5;
        }

        totalMult *= mult;
    }

    return totalMult;
}
//ㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡ
// [요구사항 (4), (11)] 공식 기반 데미지 계산식 (통합된 공격/방어 스탯 및 랭크 적용)
int BattleSystem::calculateDamage(const PokemonInstance &attacker, const PokemonInstance &defender, const Skill &skill, bool isPlayerAttacker)
{
    if (skill.power <= 0)
        return 0;

    const StatRanks &atkRanks = isPlayerAttacker ? playerRanks : enemyRanks;
    const StatRanks &defRanks = isPlayerAttacker ? enemyRanks : playerRanks;

    // [요구사항 (2), (11)] 물리/특수 구분 없이 통합된 공격(atk)과 방어(def) 랭크 배율 사용
    double effectiveAtk = max(1.0, attacker.getAtk() * getStatMultiplier(atkRanks.atk));
    double effectiveDef = max(1.0, defender.getDef() * getStatMultiplier(defRanks.def));

    // 공식 데미지 기본식: (((2 * Level / 5 + 2) * Power * (Atk / Def)) / 50 + 2)
    double baseDamage = (((2.0 * attacker.level / 5.0 + 2.0) * skill.power * (effectiveAtk / effectiveDef)) / 50.0) + 2.0;

    // [요구사항 (4)++ 추가] 자속 보정(STAB: 1.5배)
    double stab = 1.0;
    for (const auto &t : attacker.getTypes())
    {
        if (t == skill.type)
        {
            stab = 1.5;
            break;
        }
    }

    // [요구사항 (3)] 타입 상성 배율
    double effectiveness = getTypeEffectiveness(skill.type, defender.getTypes());

    // [요구사항 (4)++ 추가] 난수 보정 (0.85 ~ 1.00)
    double randomFactor = (85 + (rand() % 16)) / 100.0;

    int finalDamage = static_cast<int>(baseDamage * stab * effectiveness * randomFactor);
    if (effectiveness > 0.0 && finalDamage < 1)
    {
        finalDamage = 1;
    }

    if (effectiveness == 0.0)
    {
        addLog("[" + defender.getName() + "]에게 효과가 없다!");
    }
    else if (effectiveness >= 2.0)
    {
        addLog("효과가 굉장했다!");
    }
    else if (effectiveness < 1.0)
    {
        addLog("효과가 별로인 듯하다...");
    }

    return finalDamage;
}
//ㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡ
// 스킬사용
void BattleSystem::executeSkill(PokemonInstance &attacker, PokemonInstance &defender, int skillIndex, bool isPlayerAttacker, bool &battleEnded, bool &playerWon)
{
    // [요구사항 (2), (3), (4), (11)++ 추가] 스킬 인덱스 범위를 벗어나거나 빈 슬롯이면 아무 동작 없이 즉시 반환
    if (skillIndex < 0 || skillIndex >= 4 || attacker.skillSet[skillIndex].name.empty())
    {
        return;
    }

    Skill &skill = attacker.skillSet[skillIndex];
    // [요구사항 (7)] 기술 사용 시 PP 감소 (배틀 종료 시 복구하지 않고 유지)
    if (skill.pp <= 0)
    {
        addLog("[" + skill.name + "]의 PP가 부족하다!");
        return;
    }
    skill.pp--;
    addLog("[" + attacker.getName() + "]의 [" + skill.name + "]!");
    // [요구사항 (11)] physical / special 모두 통합 공격/방어 데미지 공식으로 처리
    if (skill.category == "physical" || skill.category == "special" || skill.category == "attack")
    {
        int dmg = calculateDamage(attacker, defender, skill, isPlayerAttacker);
        defender.currentHp = max(0, defender.currentHp - dmg);
        if (dmg > 0)
        {
            addLog("[" + defender.getName() + "]에게 " + to_string(dmg) + " 데미지!");
        }
    }

    else if (skill.category == "buff")
    {
        bool applyToPlayer = (skill.effectValue >= 0) ? isPlayerAttacker : !isPlayerAttacker;
        applyStatChange(skill.statType, skill.effectValue, applyToPlayer);
    }
    else if (skill.category == "heal")
    {
        int before = attacker.currentHp;
        attacker.currentHp = min(attacker.getMaxHp(), attacker.currentHp + skill.effectValue);
        addLog("[" + attacker.getName() + "]의 HP가 " + to_string(attacker.currentHp - before) + " 회복!");
    }

    // [요구사항 (8), (10)] 방어 포켓몬 기절 처리 및 파티 내 다음 포켓몬 교체 여부 판정
    if (defender.isFainted())
    {
        addLog("[" + defender.getName() + "]은(는) 쓰러졌다!");
        bool hasNext = handleFaintedActive(!isPlayerAttacker);
        if (!hasNext)
        {
            battleEnded = true;
            playerWon = isPlayerAttacker;
        }
    }

}
//ㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡ
// [요구사항 (8), (10)] 쓰러진 쪽의 다음 출전 가능 포켓몬 전환 (없으면 false 반환)
bool BattleSystem::handleFaintedActive(bool isPlayerSide)
{
    vector<PokemonInstance> &party = isPlayerSide ? (*playerParty) : (*enemyParty);
    int &activeIdx = isPlayerSide ? playerActiveIdx : enemyActiveIdx;

    if (!isPlayerSide)
    {
        for (size_t i = 0; i < party.size(); ++i)
        {
            if (!party[i].isFainted())
            {
                activeIdx = static_cast<int>(i);
                enemyRanks.reset();
                addLog("상대가 [" + party[activeIdx].getName() + "]을(를) 내보냈다!");
                return true;
            }
        }
        return false;
    }

    int healthyCount = 0;
    for (const auto &mon : party)
    {
        if (!mon.isFainted())
            healthyCount++;
    }
    if (healthyCount == 0)
    {
        return false;
    }

    while (true)
    {
        renderBattleUI();
        cout << "\n[쓰러진 포켓몬 교체 - HP 0인 포켓몬은 선택 불가]\n";
        for (size_t i = 0; i < party.size(); ++i)
        {
            cout << i + 1 << ". " << party[i].getName()
                 << " (HP " << party[i].currentHp << "/" << party[i].getMaxHp() << ")";
            if (party[i].isFainted())
                cout << " [기절 - 선택 불가]";
            cout << "\n";
        }
        int choice = 0;
        cout << "내보낼 포켓몬 번호 선택: ";
        cin >> choice;

        if (choice >= 1 && choice <= static_cast<int>(party.size()))
        {
            int idx = choice - 1;
            if (!party[idx].isFainted())
            {
                activeIdx = idx;
                playerRanks.reset();
                addLog("[" + party[activeIdx].getName() + "]을(를) 내보냈다!");
                return true;
            }
            cout << "HP가 0인 포켓몬은 출전할 수 없습니다!\n";
            system("pause");
        }
    }
}
//ㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡ
// [요구사항 (8)] 행동 2번(포켓몬 교체) 시 HP 0인 포켓몬 선택 불가 처리
bool BattleSystem::switchPlayerPokemonMenu()
{
    cout << "\n[파티 포켓몬 교체 (최대 3마리 운용)]\n";
    for (size_t i = 0; i < (*playerParty).size(); ++i)
    {
        cout << i + 1 << ". " << (*playerParty)[i].getName()
             << " (HP " << (*playerParty)[i].currentHp << "/" << (*playerParty)[i].getMaxHp() << ")";
        if (static_cast<int>(i) == playerActiveIdx)
            cout << " [현재 출전 중]";
        else if ((*playerParty)[i].isFainted())
            cout << " [기절 - 선택 불가]";
        cout << "\n";
    }

    int choice = 0;
    cout << "교체할 포켓몬 번호 (취소 0): ";
    cin >> choice;
    if (choice < 1 || choice > static_cast<int>((*playerParty).size()))
        return false;

    int targetIdx = choice - 1;
    if (targetIdx == playerActiveIdx)
    {
        addLog("이미 출전 중인 포켓몬입니다.");
        return false;
    }
    if ((*playerParty)[targetIdx].isFainted())
    {
        addLog("HP가 0인 포켓몬은 선택할 수 없습니다!");
        return false;
    }

    playerActiveIdx = targetIdx;
    playerRanks.reset();
    addLog("[" + (*playerParty)[playerActiveIdx].getName() + "]으로 교체했다!");
    return true;
}
//ㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡ
// [요구사항 (5)] 4. 도망가기 선택 시 확인 절차
bool BattleSystem::confirmAndTryEscape()
{
    char ans = 'n';
    cout << "\n도망가시겠습니까? [y/n]: ";
    cin >> ans;

    if (ans == 'y' || ans == 'Y')
    {
        addLog("배틀에서 도망쳤다!");
        return true;
    }
    else
    {
        addLog("도망치지 않고 배틀을 이어간다!");
        return false;
    }
}
//ㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡㅡ
// [요구사항 (6)] 배틀 중간 포획 시 확률 = ((전체hp - 현재hp) / 전체hp)
bool BattleSystem::tryCaptureWildPokemon(vector<PokemonInstance> *pcBox)
{
    if (!isWildBattle)
    {
        addLog("NPC 포켓몬은 포획할 수 없다!");
        return false;
    }

    PokemonInstance &wildMon = (*enemyParty)[enemyActiveIdx];
    int maxHp = max(1, wildMon.getMaxHp());
    int curHp = max(0, wildMon.currentHp);

    double probRatio = static_cast<double>(maxHp - curHp) / static_cast<double>(maxHp);
    int probPercent = static_cast<int>(probRatio * 100.0);

    addLog("포획하시겠습니까? 확률 : " + to_string(probPercent) + "% [y/n]");
    renderBattleUI();

    char ans = 'n';
    cout << "선택 [y/n]: ";
    cin >> ans;

    if (ans != 'y' && ans != 'Y')
    {
        addLog("포획을 취소했다.");
        return false;
    }

    double roll = (rand() % 10000) / 10000.0;
    if (roll < probRatio)
    {
        addLog("포획 성공!");
        if (pcBox != nullptr)
        {
            pcBox->push_back(wildMon);
        }
        return true;
    }
    else
    {
        addLog("포획 실패..");
        return false;
    }
}

// [요구사항 (7)] 배틀 종료 시 HP/PP는 줄어든 채 유지하고 랭크만 초기화
void BattleSystem::finalizeBattle()
{
    playerRanks.reset();
    enemyRanks.reset();
}

void BattleSystem::renderBattleUI() const
{
    system("cls");

    const int SCREEN_W = 146; // 전체 기준 폭 (오른쪽 테두리 없음)
    const int ART_ROWS = 22;  // 픽셀아트 영역 세로 줄 수
    const int LEFT_PANEL_W = 72;
    const PokemonInstance &pMon = (*playerParty)[playerActiveIdx];
    const PokemonInstance &eMon = (*enemyParty)[enemyActiveIdx];

    string pTypes = "";
    for (size_t i = 0; i < pMon.getTypes().size(); ++i)
    {
        pTypes += pMon.getTypes()[i];
        if (i + 1 < pMon.getTypes().size())
            pTypes += "/";
    }

    string eTypes = "";
    for (size_t i = 0; i < eMon.getTypes().size(); ++i)
    {
        eTypes += eMon.getTypes()[i];
        if (i + 1 < eMon.getTypes().size())
            eTypes += "/";
    }

    string topRight1 = "[적] Lv." + to_string(eMon.level) + " " + eMon.getName() + " (" + eTypes + ")";
    string topRight2 = "HP : " + to_string(eMon.currentHp) + " / " + to_string(eMon.getMaxHp());

    string botLeftInfo = "[나] Lv." + to_string(pMon.level) + " " + pMon.getName() + " (" + pTypes + ")   HP : " + to_string(pMon.currentHp) + " / " + to_string(pMon.getMaxHp());
    const vector<string> &art = getPokemonArtByName(eMon.getName());
    int artTopOffset = max(0, (ART_ROWS - static_cast<int>(art.size())) / 2);

    // 좌측 하단 2x2 칸: 1번 선택 시 스킬1~스킬4, 기본 화면에서는 1~4 커맨드
    string c11 = showSkillMenu ? (pMon.skillSet[0].name.empty() ? "(비어있음)" : pMon.skillSet[0].name) : "1. 싸운다";
    string c12 = showSkillMenu ? (pMon.skillSet[1].name.empty() ? "(비어있음)" : pMon.skillSet[1].name) : "2. 포켓몬";
    string c21 = showSkillMenu ? (pMon.skillSet[2].name.empty() ? "(비어있음)" : pMon.skillSet[2].name) : "3. 잡는다";
    string c22 = showSkillMenu ? (pMon.skillSet[3].name.empty() ? "(비어있음)" : pMon.skillSet[3].name) : "4. 도망간다";

    // 우측 배틀 로그 영역 채우기
    string logBox[7];
    logBox[0] = "================ 배틀 로그 ================";
    logBox[1] = "| ---Turn " + to_string(turnCount) + "---";
    for (int i = 0; i < 5; ++i)
    {
        if (i < static_cast<int>(battleLogs.size()))
        {
            logBox[i + 2] = " > " + battleLogs[i];
        }
        else
        {
            logBox[i + 2] = "";
        }
    }

    // 1. 상단 적 정보
    cout << string(SCREEN_W, '-') << "\n";
    cout << padLeftDisplay(topRight1, SCREEN_W) << "\n";
    cout << padLeftDisplay(topRight2, SCREEN_W) << "\n";

    // 2. 중앙 픽셀아트 영역
    for (int row = 0; row < ART_ROWS; ++row)
    {
        int artIdx = row - artTopOffset;
        if (artIdx >= 0 && artIdx < static_cast<int>(art.size()))
        {
            cout << "                                                                                     "; // 좌측 여백 (원하는 위치에 맞게 공백 수 조절)
            printPixelArtRow(art[artIdx]);
            cout << "\n";
        }
        else
        {
            cout << "\n";
        }
    }

    // 3. 하단 좌측(내 정보 & 2x2 커맨드) / 우측(배틀 로그)
    cout << padRightDisplay(botLeftInfo, LEFT_PANEL_W) << "| " << logBox[0] << "\n";
    cout << padRightDisplay(string(LEFT_PANEL_W - 1, '-'), LEFT_PANEL_W) << "| " << logBox[1] << "\n";

    string row1Menu = " " + padRightDisplay(c11, 34) + " | " + padRightDisplay(c12, 34);
    string row2Menu = " " + padRightDisplay(c21, 34) + " | " + padRightDisplay(c22, 34);

    cout << padRightDisplay(row1Menu, LEFT_PANEL_W) << "| " << logBox[2] << "\n";
    cout << padRightDisplay(string(LEFT_PANEL_W - 1, '-'), LEFT_PANEL_W) << "| " << logBox[3] << "\n";
    cout << padRightDisplay(row2Menu, LEFT_PANEL_W) << "| " << logBox[4] << "\n";
    cout << string(LEFT_PANEL_W, ' ') << "| " << logBox[5] << "\n";
    cout << string(LEFT_PANEL_W, ' ') << "| " << logBox[6] << "\n";
    cout << string(SCREEN_W, '-') << "\n";
}

bool BattleSystem::startBattle(vector<PokemonInstance> *pcBoxPtr, bool* capturedOut, bool* wonOut)
{
    if (capturedOut) *capturedOut = false;
    if (wonOut) *wonOut = false;
    bool capturedAny = false;
    // [요구사항 (9)] 파티 포켓몬 전부 HP가 0이면 배틀 시작 불가
    playerActiveIdx = findFirstHealthyIndex(*playerParty);
    enemyActiveIdx = findFirstHealthyIndex(*enemyParty);

    if (playerActiveIdx == -1)
    {
        cout << "배틀 가능한 포켓몬이 없습니다!\n";
        finalizeBattle();
        return false;
    }
    if (enemyActiveIdx == -1)
    {
        finalizeBattle();
        return true;
    }

    addLog("[" + (*enemyParty)[enemyActiveIdx].getName() + "] 배틀 시작!");

    bool battleEnded = false;
    bool playerWon = false;

    while (!battleEnded)
    {
        showSkillMenu = false;
        renderBattleUI();

        int cmd = 0;
        cout << "행동 선택 (1: 싸운다, 2: 포켓몬, 3: 잡는다, 4: 도망간다): ";
        cin >> cmd;

        if (cmd == 1)
        {
            PokemonInstance &pMon = (*playerParty)[playerActiveIdx];
            int chosenSkillIdx = -1;

            while (true)
            {
                showSkillMenu = true;
                renderBattleUI();

                int moveChoice = 0;
                cout << "스킬 선택 (1~4, 취소 0): ";
                cin >> moveChoice;

                if (moveChoice == 0)
                {
                    showSkillMenu = false;
                    break;
                }

                int idx = moveChoice - 1;
                if (idx >= 0 && idx < 4 && !pMon.skillSet[idx].name.empty())
                {
                    chosenSkillIdx = idx;
                    showSkillMenu = false;
                    break;
                }
                // 범위를 벗어나거나 빈 슬롯이면 아무 이벤트 없이 같은 화면 유지
            }

            if (chosenSkillIdx == -1)
            {
                continue;
            }

            PokemonInstance &eMon = (*enemyParty)[enemyActiveIdx];
            vector<int> validEnemySkills;
            for (int i = 0; i < 4; ++i)
            {
                if (!eMon.skillSet[i].name.empty())
                    validEnemySkills.push_back(i);
            }
            int enemyMoveIdx = validEnemySkills.empty() ? 0 : validEnemySkills[rand() % validEnemySkills.size()];

            int pBaseSpd = (pMon.getSpd() * 2 * pMon.getLevel()) / 100 + 5;
            int eBaseSpd = (eMon.getSpd() * 2 * eMon.getLevel()) / 100 + 5;

            double pSpd = pBaseSpd * getStatMultiplier(playerRanks.spd);
            double eSpd = eBaseSpd * getStatMultiplier(enemyRanks.spd);
            bool playerFirst = false;
            if (pSpd > eSpd)
            {
                playerFirst = true;
            }
            else if (pSpd < eSpd)
            {
                playerFirst = false;
            }
            else
            {
                playerFirst = (rand() % 2 == 0);
            } // 스피드 같을 시 난수 추첨

            if (playerFirst)
            {
                executeSkill((*playerParty)[playerActiveIdx], (*enemyParty)[enemyActiveIdx], chosenSkillIdx, true, battleEnded, playerWon);
                if (!battleEnded)
                {
                    executeSkill((*enemyParty)[enemyActiveIdx], (*playerParty)[playerActiveIdx], enemyMoveIdx, false, battleEnded, playerWon);
                }
            }
            else
            {
                executeSkill((*enemyParty)[enemyActiveIdx], (*playerParty)[playerActiveIdx], enemyMoveIdx, false, battleEnded, playerWon);
                if (!battleEnded)
                {
                    executeSkill((*playerParty)[playerActiveIdx], (*enemyParty)[enemyActiveIdx], chosenSkillIdx, true, battleEnded, playerWon);
                }
            }

            if (!battleEnded)
                turnCount++;
        }
        else if (cmd == 2)
        {
            if (switchPlayerPokemonMenu())
            {
                PokemonInstance &eMon = (*enemyParty)[enemyActiveIdx];
                vector<int> validEnemySkills;
                for (int i = 0; i < 4; ++i)
                {
                    if (!eMon.skillSet[i].name.empty())
                        validEnemySkills.push_back(i);
                }
                int enemyMoveIdx = validEnemySkills.empty() ? 0 : validEnemySkills[rand() % validEnemySkills.size()];
                executeSkill((*enemyParty)[enemyActiveIdx], (*playerParty)[playerActiveIdx], enemyMoveIdx, false, battleEnded, playerWon);
                if (!battleEnded)
                    turnCount++;
            }
        }
        else if (cmd == 3)
        {
            if (!isWildBattle)
            {
                addLog("NPC 배틀에서는 포획할 수 없다.");
                continue;
            }

            bool captured = tryCaptureWildPokemon(pcBoxPtr);
            if (captured)
            {
                capturedAny = true;
                battleEnded = true;
                playerWon = true;
            }
            else
            {
                // 포획 시도가 우선이며, 실패 시 상대가 기술 사용하고 다음 턴으로 진행
                PokemonInstance &eMon = (*enemyParty)[enemyActiveIdx];
                vector<int> validEnemySkills;
                for (int i = 0; i < 4; ++i)
                {
                    if (!eMon.skillSet[i].name.empty())
                        validEnemySkills.push_back(i);
                }
                int enemyMoveIdx = validEnemySkills.empty() ? 0 : validEnemySkills[rand() % validEnemySkills.size()];
                executeSkill((*enemyParty)[enemyActiveIdx], (*playerParty)[playerActiveIdx], enemyMoveIdx, false, battleEnded, playerWon);
                if (!battleEnded)
                    turnCount++;
            }
        }
        else if (cmd == 4)
        {
            // [요구사항 (5)] y 선택 시 배틀 종료, n 선택 시 배틀 이어가기
            if (confirmAndTryEscape())
            {
                finalizeBattle();
                renderBattleUI();
                cout << "\n배틀을 종료했습니다.\n";
                system("pause");
                return true;
            }
            // n 선택 시 턴을 넘기지 않고 다시 행동 선택(1~4)으로 복귀
        }
    }

    // [요구사항 (7)] 배틀 종료 후 랭크 초기화 (HP/PP는 그대로 유지)
    finalizeBattle();
    renderBattleUI();
    if (playerWon)
    {
        cout << "\n배틀 승리!\n";
        //승리시 포획 여부
        if (isWildBattle && !capturedAny && pcBoxPtr != nullptr)
        {
            PokemonInstance &defeatedWild = (*enemyParty)[enemyActiveIdx];
            char ans = 'n';
            cout << "[" << defeatedWild.getName() << "]을(를) 포획하시겠습니까? [y/n]: ";
            cin >> ans;

            if (ans == 'y' || ans == 'Y')
            {
                PokemonInstance caughtMon = defeatedWild;
                caughtMon.currentHp = caughtMon.getMaxHp(); // PC 보관용 HP 복구(기절 상태 유지하려면 제거)
                pcBoxPtr->push_back(caughtMon);
                capturedAny = true;
                cout << "[" << caughtMon.getName() << "]이(가) PC에 추가되었습니다!\n";
            }
            else
            {
                cout << "포획하지 않고 넘어갔습니다.\n";
            }
        }
        if (wonOut)
        {
            *wonOut = playerWon;
        }
    }
    else
    {
        cout << "\n파티의 모든 포켓몬이 쓰러졌습니다.\n";
    }

    if (capturedOut != nullptr)
    {
        *capturedOut = capturedAny;
    }

    system("pause");
    return playerWon;
}
