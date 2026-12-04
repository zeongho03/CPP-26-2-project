#pragma once

#include <string>
#include <vector>

// 포켓몬 이름으로 해당 픽셀아트 행(vector<string>) 목록 반환
const std::vector<std::string>& getPokemonArtByName(const std::string& name);

// 픽셀아트 한 줄을 ANSI 색상/흰색 배경으로 콘솔에 출력
void printPixelArtRow(const std::string& row);

// 전체 픽셀아트 블록 출력 (단독 테스트/출력용)
void printPokemon(const std::vector<std::string>& pokemon);