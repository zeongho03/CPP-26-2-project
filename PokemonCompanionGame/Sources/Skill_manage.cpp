#include <iostream>
#include <windows.h>
#include <string>
#include <vector>
#include "Skill_manage.h"
using namespace std;
//3-(2)
//각 포켓몬마다 배울 수 있는 스킬들을 미리 정해놓습니다.
//타입 & 스토리를 고려합니다.
//배울 수 있는 스킬이 너무 많은 경우에는, 본 게임의 목적에 초점을 맞춰, 유저가 혼란스럽지 않게 그 수를 임의로 조정했습니다.
//추가 및 삭제가 쉽습니다.

//각 포켓몬별 스킬풀 통합 관리
vector<string> getLearnableSkills(const string& pokemonName) {
    if (pokemonName == "피카츄"){
        return {"전기쇼크", "플래시", "스파크","방전", "10만볼트", "번개", 
            "전광석화", "페인트", "힘껏치기", "고속이동", "일렉트릭네트"};
    }
    else if (pokemonName == "라이츄"){
        return {"전기쇼크", "플래시", "스파크","방전", "10만볼트", "번개", 
            "전광석화", "페인트", "힘껏치기", "고속이동", "일렉트릭네트", 
            "나쁜음모", "번개번치", "불꽃펀치", "파괴광선"};
    }
    else if (pokemonName == "꼬부기"){
        return {"물대포", "물의파동", "아쿠아테일", "하이드로펌프", "방어", "몸통박치기"};
    }
    else if (pokemonName == "어니부기"){
        return {"물대포", "물의파동", "아쿠아테일", "하이드로펌프", "방어", "몸통박치기", "한랭주의보", "회전부리", "하이드로캐논"};
    }
    else if (pokemonName == "거북왕"){
        return {"물대포", "물의파동", "아쿠아테일", "하이드로펌프", "방어", "몸통박치기", 
            "한랭주의보", "회전부리", "하이드로캐논", "러스터캐논", "철벽", "웨이브태클"};
    }
    else if (pokemonName == "파이리"){
        return  {"불꽃세례", "불꽃어금니", "회오리불꽃", "화염방사", "불대문자", "무서운얼굴"};
    }
    else if (pokemonName == "리자드"){
        return {"불꽃세례", "불꽃어금니", "회오리불꽃", "화염방사", "불대문자", "무서운얼굴", 
            "플레어드라이브", "번개펀치", "섀도클로"};
    }
    else if (pokemonName == "리자몽"){
        return {"불꽃세례", "불꽃어금니", "회오리불꽃", "화염방사", "불대문자", "무서운얼굴", 
            "플레어드라이브", "번개펀치", "섀도클로", "에어슬래시", "날개쉬기", "열풍", 
            "플레어드라이브"};
    }
    else if (pokemonName == "링곰"){
        return {"할퀴기", "베어가르기", "힘껏치기", "이판사판태클", "속여때리기", 
            "치근거리기", "지진"};
    }
    //다투곰 삭제 -> 깜지곰으로 대체(링곰의 진화전 형태)
    else if (pokemonName == "깜지곰"){
        return {"할퀴기", "보복", "베어가르기"};
    }
    else if (pokemonName == "랄토스"){
        return {"염동력", "사이코쇼크", "드레인키스"};
    }
    else if (pokemonName == "킬리아"){
        return {"염동력", "사이코쇼크", "드레인키스", "매지컬샤인", "리프레시", 
            "문포스", "사이코키네시스"};
    }
    else if (pokemonName == "가디안"){
        return {"염동력", "사이코쇼크", "드레인키스", "매지컬샤인", "리프레시", 
            "문포스", "사이코키네시스", "치유소원", "미래예지", "기합구슬"};
    }
    else if (pokemonName == "해너츠"){
        return {"잎날가르기", "몸통박치기", "성장"};
    }
    else if (pokemonName == "해루미"){
        return {"잎날가르기", "몸통박치기", "성장", "화염방사", "리프스톰", "쾌청", "기가드레인"};
    }
    //추가
    else if (pokemonName == "잉어킹"){
        return {"튀어오르기", "몸통박치기"};
    }
    else if (pokemonName == "갸라도스"){
        return {"물기", "폭포오르기", "깨물어부수기", "지진", "얼음엄니", "냉동빔", "용의춤"};
    }
    else if (pokemonName == "딥상어동"){
        return {"모래지옥", "몸통박치기", "용의숨결", "땅고르기", "물기", "베어가르기"};
    }
    else if (pokemonName == "한바이트"){
        return {"모래지옥", "몸통박치기", "용의숨결", "땅고르기", "물기", "베어가르기", "머드샷", "회오리"};
    }
    else if (pokemonName == "한카리아스"){
        return {"모래지옥", "몸통박치기", "용의숨결", "땅고르기", "물기", "깨물어부수기", "베어가르기", "머드샷", "회오리", "지진", "역린", "칼춤"};
    }
    else if (pokemonName == "꾸꾸리"){
        return {"몸통박치기", "얼음뭉치"};
    }
    else if (pokemonName == "메꾸리"){
        return {"몸통박치기", "얼음뭉치", "눈싸라기", "땅고르기", "스톤에지"};
    }
    else if (pokemonName == "맘모꾸리"){
        return {"몸통박치기", "얼음뭉치", "눈싸라기", "땅고르기", "스톤에지", "얼음엄니", "눈사태", "지진", "10만마력", "대지의힘"};
    }

    else {return {};}
}


//스킬 데이터 - 스킬 타입, 카테고리, 수치 등 상세정보
Skill getSkillData(const string& name) {
    // --- 전기 타입 ---
    if (name == "전기쇼크") return Skill{"전기쇼크", "전기", "special", 40, 30, 0, 0};
    if (name == "스파크")   return Skill{"스파크", "전기", "physical", 65, 20, 0, 0};
    if (name == "방전")     return Skill{"방전", "전기", "special", 80, 15, 0, 0};
    if (name == "10만볼트") return Skill{"10만볼트", "전기", "special", 90, 15, 0, 0};
    if (name == "번개")     return Skill{"번개", "전기", "special", 110, 10, 0, 0};
    if (name == "일렉트릭네트") return Skill{"일렉트릭네트", "전기", "special", 55, 15, 0, 0};
    if (name == "번개펀치") return Skill{"번개펀치", "전기", "physical", 75, 15, 0, 0};
    if (name == "번개엄니") return Skill{"번개엄니", "전기", "physical", 65, 15, 0, 0};

    // --- 물/얼음 타입 ---
    if (name == "물대포")   return Skill{"물대포", "물", "special", 40, 25, 0, 0};
    if (name == "물의파동") return Skill{"물의파동", "물", "special", 60, 20, 0, 0};
    if (name == "아쿠아테일") return Skill{"아쿠아테일", "물", "physical", 90, 10, 0, 0};
    if (name == "하이드로펌프") return Skill{"하이드로펌프", "물", "special", 110, 5, 0, 0};
    if (name == "하이드로캐논") return Skill{"하이드로캐논", "물", "special", 150, 5, 0, 0};
    if (name == "웨이브태클") return Skill{"웨이브태클", "물", "physical", 120, 15, 0, 0};
    if (name == "폭포오르기") return Skill{"폭포오르기", "물", "physical", 80, 15, 0, 0};
    if (name == "파도타기") return Skill{"파도타기", "물", "physical", 90, 15, 0, 0};
    if (name == "얼음엄니") return Skill{"얼음엄니", "얼음", "physical", 65, 15, 0, 0};
    if (name == "냉동빔") return Skill{"냉동빔", "얼음", "physical", 90, 10, 0, 0};
    if (name == "한랭주의보") return Skill{"한랭주의보", "얼음", "special", 70, 15, 0, 0};
    if (name == "얼음뭉치") return Skill{"얼음뭉치", "얼음", "physical", 40, 30, 0, 0};
    if (name == "눈싸라기") return Skill{"눈싸라기", "얼음", "physical", 40, 25, 0, 0};
    if (name == "눈사태") return Skill{"눈사태", "얼음", "physical", 60, 10, 0, 0};

    // --- 불꽃 타입 ---
    if (name == "불꽃세례") return Skill{"불꽃세례", "불꽃", "special", 40, 25, 0, 0};
    if (name == "불꽃어금니") return Skill{"불꽃어금니", "불꽃", "physical", 65, 15, 0, 0};
    if (name == "회오리불꽃") return Skill{"회오리불꽃", "불꽃", "special", 35, 15, 0, 0};
    if (name == "화염방사") return Skill{"화염방사", "불꽃", "special", 90, 15, 0, 0};
    if (name == "불대문자") return Skill{"불대문자", "불꽃", "special", 110, 5, 0, 0};
    if (name == "플레어드라이브") return Skill{"플레어드라이브", "불꽃", "physical", 120, 15, 0, 0};
    if (name == "열풍")     return Skill{"열풍", "불꽃", "special", 95, 10, 0, 0};
    if (name == "쾌청")     return Skill{"쾌청", "불꽃", "buff", 0, 5, 0, 0};

    // --- 풀 타입 ---
    if (name == "잎날가르기") return Skill{"잎날가르기", "풀", "physical", 55, 25, 0, 0};
    if (name == "리프스톰") return Skill{"리프스톰", "풀", "special", 130, 5, 0, 0};
    if (name == "기가드레인") return Skill{"기가드레인", "풀", "special", 75, 10, 0, 0};

    // --- 에스퍼 / 페어리 타입 ---
    if (name == "염동력")   return Skill{"염동력", "에스퍼", "special", 50, 25, 0, 0};
    if (name == "사이코쇼크") return Skill{"사이코쇼크", "에스퍼", "special", 80, 10, 0, 0};
    if (name == "드레인키스") return Skill{"드레인키스", "페어리", "special", 50, 10, 0, 0};
    if (name == "매지컬샤인") return Skill{"매지컬샤인", "페어리", "special", 80, 10, 0, 0};
    if (name == "문포스")   return Skill{"문포스", "페어리", "special", 95, 15, 0, 0};
    if (name == "사이코키네시스") return Skill{"사이코키네시스", "에스퍼", "special", 90, 10, 0, 0};
    if (name == "치유소원") return Skill{"치유소원", "에스퍼", "heal", 0, 10, 0, 100};
    if (name == "미래예지") return Skill{"미래예지", "에스퍼", "special", 120, 10, 0, 0};
    if (name == "고속이동") return Skill{"고속이동", "에스퍼", "buff", 0, 30, 5, 2};
    if (name == "치근거리기") return Skill{"치근거리기", "페어리", "physical", 90, 10, 0, 0};
    if (name == "사념의박치기") return Skill{"사념의박치기", "에스퍼", "physical", 80, 15, 0, 0};

    // --- 노말 타입 ---
    if (name == "전광석화") return Skill{"전광석화", "노말", "physical", 40, 30, 0, 0};
    if (name == "페인트")   return Skill{"페인트", "노말", "physical", 30, 10, 0, 0};
    if (name == "파괴광선") return Skill{"파괴광선", "노말", "special", 150, 5, 0, 0};
    if (name == "무서운얼굴") return Skill{"무서운얼굴", "노말", "buff", 0, 10, 5, -2};
    if (name == "할퀴기")   return Skill{"할퀴기", "노말", "physical", 40, 35, 0, 0};
    if (name == "베어가르기") return Skill{"베어가르기", "노말", "physical", 70, 20, 0, 0};
    if (name == "이판사판태클") return Skill{"이판사판태클", "노말", "physical", 120, 15, 0, 0};
    if (name == "몸통박치기") return Skill{"몸통박치기", "노말", "physical", 40, 35, 0, 0};
    if (name == "리프레시") return Skill{"리프레시", "노말", "heal", 0, 20, 0, 20};
    if (name == "튀어오르기") return Skill{"튀어오르기", "노말", "physical", 0, 40, 0, 0};
    if (name == "플래시")   return Skill{"플래시", "노말", "buff", 0, 20, 2, -1};
    if (name == "성장")     return Skill{"성장", "노말", "buff", 0, 20, 3, 1};
    if (name == "칼춤") return Skill{"칼춤", "노말", "buff", 0, 20, 1, 2};
    if (name == "신속") return Skill{"신속", "노말", "physical", 80, 5, 0, 0};

    // --- 격투 타입 ---
    if (name == "힘껏치기") return Skill{"힘껏치기", "격투", "physical", 40, 35, 0, 0};
    if (name == "인파이트") return Skill{"인파이트", "격투", "physical", 120, 5, 0, 0};
    if (name == "기합구슬") return Skill{"기합구슬", "격투", "special", 120, 5, 0, 0};
    if (name == "깨뜨리기") return Skill{"깨뜨리기", "격투", "physical", 75, 15, 0, 0};

    // --- 악 타입 ---
    if (name == "나쁜음모") return Skill{"나쁜음모", "악", "buff", 0, 20, 3, 2};
    if (name == "속여때리기") return Skill{"속여때리기", "악", "physical", 60, 20, 0, 0};
    if (name == "깨물어부수기") return Skill{"깨물어부수기", "악", "physical", 80, 15, 0, 0};
    if (name == "보복") return Skill{"보복", "악", "physical", 50, 10, 0, 0};
    if (name == "물기") return Skill{"물기", "악", "physical", 60, 25, 0, 0};
    if (name == "베어가르기") return Skill{"베어가르기", "악", "physical", 70, 20, 0, 0};

    // --- 고스트 타입 ---
    if (name == "섀도클로") return Skill{"섀도클로", "고스트", "physical", 70, 15, 0, 0};

    // --- 비행 타입 ---
    if (name == "에어슬래시") return Skill{"에어슬래시", "비행", "special", 75, 15, 0, 0};
    if (name == "날개쉬기") return Skill{"날개쉬기", "비행", "heal", 0, 10, 0, 50};
    if (name == "회전부리") return Skill{"회전부리", "비행", "physical", 80, 20, 0, 0};

    // --- 땅/바위 타입 ---
    if (name == "지진")     return Skill{"지진", "땅", "physical", 100, 10, 0, 0};
    if (name == "10만마력") return Skill{"10만마력", "땅", "physical", 95, 10, 0, 0};
    if (name == "모래지옥") return Skill{"모래지옥", "땅", "physical", 35, 15, 0, 0};
    if (name == "땅고르기") return Skill{"땅고르기", "땅", "physical", 60, 20, 0, 0};
    if (name == "머드샷") return Skill{"머드샷", "땅", "physical", 55, 15, 0, 0};
    if (name == "스톤에지") return Skill{"스톤에지", "바위", "physical", 100, 5, 0, 0};
    if (name == "대지의힘") return Skill{"대지의힘", "땅", "physical", 90, 10, 0, 0};


    // --- 강철 타입 ---
    if (name == "러스터캐논") return Skill{"러스터캐논", "강철", "special", 80, 10, 0, 0};
    if (name == "코멧펀치") return Skill{"코멧펀치", "강철", "physical", 90, 10, 0, 0};
    if (name == "불릿펀치") return Skill{"불릿펀치", "강철", "physical", 40, 30, 0, 0};

    // --- 드래곤 타입 ---
    if (name == "용의춤") return Skill{"용의춤", "드래곤", "buff", 0, 20, 1, 1};
    if (name == "용의숨결") return Skill{"용의숨결", "드래곤", "physical", 60, 20, 0, 0};
    if (name == "회오리") return Skill{"회오리", "드래곤", "physical", 40, 20, 0, 0};
    if (name == "역린") return Skill{"역린", "드래곤", "physical", 120, 10, 0, 0};
    if (name == "용성군") return Skill{"용성군", "드래곤", "physical", 130, 5, 0, 0};

    return Skill{"알수없음", "노말", "none", 0, 0, 0, 0};
}