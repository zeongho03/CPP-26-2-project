#include <algorithm>
#include <cctype>
#include <conio.h>
#include <iostream>
#include <string>
#include <vector>
#include "MapEvent.h"
#include "Skill_manage.h"
#include "PartyPcUI.h"
using namespace std;

namespace {

int displayWidth(const string& str) {
    int width = 0;
    for (size_t i = 0; i < str.size();) {
        unsigned char c = static_cast<unsigned char>(str[i]);
        if (c < 0x80) {
            width += 1;
            i += 1;
        } else if ((c & 0xE0) == 0xC0) {
            width += 2;
            i += 2;
        } else if ((c & 0xF0) == 0xE0) {
            width += 2;
            i += 3;
        } else {
            width += 2;
            i += 4;
        }
    }
    return width;
}

string padRight(const string& text, int targetWidth) {
    int w = displayWidth(text);
    if (w >= targetWidth) return text;
    return text + string(targetWidth - w, ' ');
}

string formatTypes(const PokemonInstance& mon) {
    const auto& types = mon.getTypes();
    if (types.empty()) return "없음";
    string out;
    for (size_t i = 0; i < types.size(); ++i) {
        out += types[i];
        if (i + 1 < types.size()) out += "/";
    }
    return out;
}

int getMaxPpForSkill(const Skill& skill) {
    if (skill.name.empty()) return 0;
    Skill master = getSkillData(skill.name);
    return (master.pp > 0) ? master.pp : max(skill.pp, 0);
}

void flushCinLine() {
    cin.clear();
    cin.ignore(10000, '\n');
}

bool hasAnyEvolvable(const vector<PokemonInstance>& list) {
    for (const auto& mon : list) {
        if (mon.canEvolve()) return true;
    }
    return false;
}

void evolveListWithLog(vector<PokemonInstance>& list, string& outLog) {
    for (auto& mon : list) {
        if (mon.canEvolve()) {
            string beforeName = mon.getName();
            mon.evolve();
            string afterName = mon.getName();
            outLog += beforeName + "이 " + afterName + "로 진화했습니다!\n";
        }
    }
}

// PC -> 파티 편성(최대 3마리, 기존 configurePartyFromPC 규칙 정합)
void configurePartyQuick(vector<PokemonInstance>& pcBox, vector<PokemonInstance>& activeParty) {
    if (pcBox.empty()) {
        cout << "\nPC에 저장된 포켓몬이 없습니다.\n";
        cout << "아무 키나 누르면 PC로 돌아갑니다...";
        _getch();
        return;
    }

    while (true) {
        system("cls");
        cout << "=== PC <-> 파티 자리 교체 / 편성 (파티 최대 3마리) ===\n\n";

        cout << "[현재 파티]\n";
        for (int i = 0; i < 3; ++i) {
            if (i < static_cast<int>(activeParty.size())) {
                cout << "  " << (i + 1) << "번: " << activeParty[i].getName()
                     << " (Lv." << activeParty[i].level
                     << ", HP " << activeParty[i].currentHp << "/" << activeParty[i].getMaxHp() << ")\n";
            } else {
                cout << "  " << (i + 1) << "번: (빈 슬롯)\n";
            }
        }

        cout << "\n[PC 보관함]\n";
        for (size_t i = 0; i < pcBox.size(); ++i) {
            cout << "  " << (i + 1) << "번: " << pcBox[i].getName()
                 << " (Lv." << pcBox[i].level
                 << ", HP " << pcBox[i].currentHp << "/" << pcBox[i].getMaxHp() << ")\n";
        }

        int pcPick = 0;
        cout << "\n파티로 보낼 PC 번호 (0: 완료): ";
        if (!(cin >> pcPick)) {
            flushCinLine();
            continue;
        }
        if (pcPick == 0) {
            flushCinLine();
            break;
        }
        if (pcPick < 1 || pcPick > static_cast<int>(pcBox.size())) {
            flushCinLine();
            cout << "잘못된 PC 번호입니다.\n";
            system("pause");
            continue;
        }

        int partySlot = 0;
        cout << "배치할 파티 슬롯 번호 (1~3): ";
        if (!(cin >> partySlot) || partySlot < 1 || partySlot > 3) {
            flushCinLine();
            cout << "잘못된 파티 슬롯 번호입니다.\n";
            system("pause");
            continue;
        }
        flushCinLine();

        size_t pcIdx = static_cast<size_t>(pcPick - 1);
        size_t partyIdx = static_cast<size_t>(partySlot - 1);

        if (partyIdx < activeParty.size()) {
            std::swap(activeParty[partyIdx], pcBox[pcIdx]);
            cout << "[" << activeParty[partyIdx].getName() << "]을 파티에 추가했습니다.\n";
        } else if (partyIdx == activeParty.size()) {
            string addedName = pcBox[pcIdx].getName();
            activeParty.push_back(pcBox[pcIdx]);
            pcBox.erase(pcBox.begin() + static_cast<long long>(pcIdx));
            cout << "[" << addedName << "]을 파티에 추가했습니다.\n";
        } else {
            cout << "앞쪽 빈 슬롯부터 순서대로 선택해 주세요.\n";
        }
        system("pause");
    }
}

void movePartyToPc(vector<PokemonInstance>& pcBox, vector<PokemonInstance>& activeParty) {
    if (activeParty.empty()) {
        cout << "\n파티에 포켓몬이 없습니다.\n";
        _getch();
        return;
    }
    cout << "\nPC로 보낼 파티 번호 (1~" << activeParty.size() << ", 취소 0): ";
    int pick = 0;
    if (!(cin >> pick)) {
        flushCinLine();
        return;
    }
    if (pick >= 1 && pick <= static_cast<int>(activeParty.size())) {
        PokemonInstance moved = activeParty[pick - 1];
        activeParty.erase(activeParty.begin() + (pick - 1));
        pcBox.push_back(moved);
        cout << "[" << moved.getName() << "]을(를) PC로 보냈습니다.\n";
    }
    flushCinLine();
    cout << "아무 키나 누르면 PC로 돌아갑니다...";
    _getch();
}

void drawPcCard(const vector<PokemonInstance>& pcBox, size_t startIdx, int colWidth) {
    string lineName = "";
    string lineHp = "";

    for (size_t i = 0; i < 3; ++i) {
        size_t idx = startIdx + i;
        string nameCell, hpCell;
        if (idx < pcBox.size()) {
            const auto& mon = pcBox[idx];
            nameCell = "|" + to_string(idx + 1) + "." + mon.getName() + " 타입:" + formatTypes(mon);
            hpCell = "|HP " + to_string(mon.currentHp) + "/" + to_string(mon.getMaxHp());
        } else {
            nameCell = "|" + to_string(idx + 1) + ".(빈 슬롯)";
            hpCell = "|HP -/-";
        }
        lineName += padRight(nameCell, colWidth);
        lineHp += padRight(hpCell, colWidth);
    }
    lineName += "|";
    lineHp += "|";

    cout << lineName << "\n" << lineHp << "\n";
}

void drawPartyRow(const vector<PokemonInstance>& activeParty, int colWidth) {
    string rowName, rowHp;
    string rowSkill[4];

    for (int i = 0; i < 3; ++i) {
        if (i < static_cast<int>(activeParty.size())) {
            const auto& mon = activeParty[i];
            rowName += padRight("|" + to_string(i + 1) + "." + mon.getName() + " (" + formatTypes(mon) + ")", colWidth);
            rowHp += padRight("|HP " + to_string(mon.currentHp) + "/" + to_string(mon.getMaxHp()), colWidth);

            for (int s = 0; s < 4; ++s) {
                const Skill& sk = mon.skillSet[s];
                string cell;
                if (sk.name.empty()) {
                    cell = "|" + to_string(s + 1) + ".(비어있음)";
                } else {
                    int maxPp = getMaxPpForSkill(sk);
                    cell = "|" + sk.name + " " + sk.type + " " + to_string(sk.pp) + "/" + to_string(maxPp);
                }
                rowSkill[s] += padRight(cell, colWidth);
            }
        } else {
            rowName += padRight("|" + to_string(i + 1) + ".(빈 슬롯)", colWidth);
            rowHp += padRight("|HP -/-", colWidth);
            for (int s = 0; s < 4; ++s) {
                rowSkill[s] += padRight("|(없음)", colWidth);
            }
        }
    }

    rowName += "|";
    rowHp += "|";
    for (int s = 0; s < 4; ++s) rowSkill[s] += "|";

    cout << rowName << "\n" << rowHp << "\n";
    for (int s = 0; s < 4; ++s) cout << rowSkill[s] << "\n";
}

} // namespace

void openPcUI(MapData& gameMap,
              int playerX,
              int playerY,
              vector<PokemonInstance>& pcBox,
              vector<PokemonInstance>& activeParty) {
    const int COL_W = 34;
    const int TOTAL_W = COL_W * 3 + 1;

    EvolutionUiState evoState;
    bool evoDismissed = false;

    while (true) {
        refreshEvolutionPrompt(activeParty, pcBox, evoState);
        if (evoDismissed) {
            evoState.hasPrompt = false;
        }

        system("cls");
        cout << "PC\n" << string(TOTAL_W, '-') << "\n";
        drawPcCard(pcBox, 0, COL_W);
        cout << string(TOTAL_W, '-') << "\n";
        drawPcCard(pcBox, 3, COL_W);
        cout << string(TOTAL_W, '-') << "\n";
        if (pcBox.size() > 6) {
            cout << "  ... 외 " << (pcBox.size() - 6) << "마리 보관 중\n";
        }
        cout << "\n[F] 파티 편성(최대 3)  |  [D] 파티->PC 보관  |  [M] 파티 UI  |  [ESC] 뒤로가기\n";
        renderEvolutionFooter(evoState);

        int key = _getch();
        if (key == 27) {
            break;
        }

        char ch = static_cast<char>(tolower(static_cast<unsigned char>(key)));
        if (evoState.hasPrompt && (ch == 'y' || ch == 'n')) {
            if (ch == 'n') {
                evoDismissed = true;
            }
            handleEvolutionKeyInUi(ch, activeParty, pcBox, evoState);
            continue;
        }

        if (ch == 'f') {
            configurePartyQuick(pcBox, activeParty);
            evoDismissed = false;
        } else if (ch == 'd') {
            movePartyToPc(pcBox, activeParty);
            evoDismissed = false;
        } else if (ch == 'm') {
            openPartyUI(gameMap, playerX, playerY, pcBox, activeParty);
            evoDismissed = false;
        }
    }
    renderGameScreen(gameMap, playerX, playerY);
}

void openPartyUI(MapData& gameMap,
                 int playerX,
                 int playerY,
                 vector<PokemonInstance>& pcBox,
                 vector<PokemonInstance>& activeParty) {
    const int COL_W = 38;
    const int TOTAL_W = COL_W * 3 + 1;

    EvolutionUiState evoState;
    bool evoDismissed = false;

    while (true) {
        refreshEvolutionPrompt(activeParty, pcBox, evoState);
        if (evoDismissed) {
            evoState.hasPrompt = false;
        }

        system("cls");
        cout << "파티\n" << string(TOTAL_W, '-') << "\n";
        drawPartyRow(activeParty, COL_W);
        cout << string(TOTAL_W, '-') << "\n";
        cout << "입력 - esc : 뒤로가기 / o - 스킬 수정 / p - PC UI\n";
        renderEvolutionFooter(evoState);

        int key = _getch();
        if (key == 27) {
            break;
        }

        char ch = static_cast<char>(tolower(static_cast<unsigned char>(key)));
        if (evoState.hasPrompt && (ch == 'y' || ch == 'n')) {
            if (ch == 'n') {
                evoDismissed = true;
            }
            handleEvolutionKeyInUi(ch, activeParty, pcBox, evoState);
            continue;
        }

        if (ch == 'o') {
            openSkillEquipUI(activeParty, -1);
            evoDismissed = false;
        } else if (ch == 'p') {
            openPcUI(gameMap, playerX, playerY, pcBox, activeParty);
            break;
        }
    }
    renderGameScreen(gameMap, playerX, playerY);
}

void openSkillEquipUI(vector<PokemonInstance>& activeParty, int initialPokemonIdx) {
    if (activeParty.empty()) {
        system("cls");
        cout << "파티에 포켓몬이 없습니다.\n[ESC] 뒤로가기\n";
        while (_getch() != 27) {}
        return;
    }

    int selectedIdx = initialPokemonIdx;
    if (selectedIdx < 0 || selectedIdx >= static_cast<int>(activeParty.size())) {
        while (true) {
            system("cls");
            for (size_t i = 0; i < activeParty.size(); ++i) {
                if (i > 0) cout << " ";
                cout << (i + 1) << ". " << activeParty[i].getName();
            }
            cout << "\n스킬을 수정할 포켓몬 번호를 입력하세요 : (1~" << activeParty.size() << ", ESC: 뒤로가기)\n";

            int key = _getch();
            if (key == 27) {
                return;
            }
            if (key >= '1' && key < '1' + static_cast<int>(activeParty.size())) {
                selectedIdx = key - '1';
                break;
            }
        }
    }

    PokemonInstance& mon = activeParty[selectedIdx];
    const vector<string> pool = getLearnableSkills(mon.getName());
    string lastMessage;

    while (true) {
        system("cls");
        cout << mon.getName() << " (" << formatTypes(mon) << ")\n";
        for (int s = 0; s < 4; ++s) {
            const string& skName = mon.skillSet[s].name;
            cout << (s + 1) << ". " << (skName.empty() ? "(비어있음)" : skName) << "\n";
        }
        cout << "------------------\n";
        cout << "(장착가능 스킬풀)\n";
        for (size_t i = 0; i < pool.size(); ++i) {
            cout << (i + 1) << "." << pool[i] << "\n";
        }
        cout << "------------------\n";
        if (!lastMessage.empty()) {
            cout << lastMessage << "\n";
        }
        cout << "장착 희망 슬롯 (1~4, ESC: 파티 UI로 이동): ";

        int key = _getch();
        if (key == 27) {
            return;
        }
        if (key < '1' || key > '4') {
            lastMessage = "1~4 슬롯 또는 ESC를 입력하세요.";
            continue;
        }
        int slotIdx = key - '1';

        int poolChoice = 0;
        cout << slotIdx + 1 << "\n교체 희망 스킬 번호 (1~" << pool.size() << ", 취소 0): ";
        if (!(cin >> poolChoice)) {
            flushCinLine();
            lastMessage = "숫자만 입력하세요.";
            continue;
        }
        flushCinLine();

        if (poolChoice == 0) {
            lastMessage = "장착을 취소했습니다.";
            continue;
        }
        if (poolChoice < 1 || poolChoice > static_cast<int>(pool.size())) {
            lastMessage = "잘못된 스킬 번호입니다.";
            continue;
        }

        string chosenName = pool[poolChoice - 1];
        bool duplicate = false;
        for (int s = 0; s < 4; ++s) {
            if (s != slotIdx && mon.skillSet[s].name == chosenName) {
                duplicate = true;
                break;
            }
        }
        if (duplicate) {
            lastMessage = "[" + chosenName + "]은(는) 이미 다른 슬롯에 장착되어 있습니다.";
            continue;
        }

        Skill data = getSkillData(chosenName);
        if (data.name == "알수없음" || data.name.empty()) {
            data = Skill{chosenName, formatTypes(mon), "physical", 40, 20, 0, 0};
        }
        mon.skillSet[slotIdx] = data;
        lastMessage = "(" + chosenName + ")을(를) " + to_string(slotIdx + 1) + "번 슬롯에 장착했습니다!";
    }
}

void refreshEvolutionPrompt(const vector<PokemonInstance>& party,
                            const vector<PokemonInstance>& pcBox,
                            EvolutionUiState& uiState) {
    if (!uiState.resultMessage.empty()) return;
    uiState.hasPrompt = hasAnyEvolvable(party) || hasAnyEvolvable(pcBox);
}

bool handleEvolutionKeyInUi(char key,
                            vector<PokemonInstance>& party,
                            vector<PokemonInstance>& pcBox,
                            EvolutionUiState& uiState) {
    if (!uiState.hasPrompt) return false;

    char c = static_cast<char>(tolower(static_cast<unsigned char>(key)));
    if (c == 'y') {
        string log;
        evolveListWithLog(party, log);
        evolveListWithLog(pcBox, log);

        uiState.hasPrompt = false;
        uiState.resultMessage = log;
        return true;
    }

    if (c == 'n') {
        uiState.hasPrompt = false;
        uiState.resultMessage.clear();
        return true;
    }

    return false;
}

void renderEvolutionFooter(const EvolutionUiState& uiState) {
    if (uiState.hasPrompt) {
        cout << "\n진화가능한 포켓몬이 있습니다. 진화하시겠습니까?[y/n]\n";
    } else if (!uiState.resultMessage.empty()) {
        cout << "\n" << uiState.resultMessage;
    }
}