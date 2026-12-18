#include "chip8.h"

#include <algorithm> // std::copy
#include <fstream>   // std::ifstream
#include <iterator>  // std::istreambuf_iterator
#include <vector>

namespace {

// 0~F 를 그리는 4x5 픽셀 글꼴. 한 글자 = 5바이트, 각 바이트의 위쪽 4비트가 한 줄이다.
// 예) 0 = 0xF0 0x90 0x90 0x90 0xF0
//     11110000   ****
//     10010000   *  *
//     10010000   *  *
//     10010000   *  *
//     11110000   ****
constexpr std::array<std::uint8_t, 80> kFont = {
    0xF0, 0x90, 0x90, 0x90, 0xF0, // 0
    0x20, 0x60, 0x20, 0x20, 0x70, // 1
    0xF0, 0x10, 0xF0, 0x80, 0xF0, // 2
    0xF0, 0x10, 0xF0, 0x10, 0xF0, // 3
    0x90, 0x90, 0xF0, 0x10, 0x10, // 4
    0xF0, 0x80, 0xF0, 0x10, 0xF0, // 5
    0xF0, 0x80, 0xF0, 0x90, 0xF0, // 6
    0xF0, 0x10, 0x20, 0x40, 0x40, // 7
    0xF0, 0x90, 0xF0, 0x90, 0xF0, // 8
    0xF0, 0x90, 0xF0, 0x10, 0xF0, // 9
    0xF0, 0x90, 0xF0, 0x90, 0x90, // A
    0xE0, 0x90, 0xE0, 0x90, 0xE0, // B
    0xF0, 0x80, 0x80, 0x80, 0xF0, // C
    0xE0, 0x90, 0x90, 0x90, 0xE0, // D
    0xF0, 0x80, 0xF0, 0x80, 0xF0, // E
    0xF0, 0x80, 0xF0, 0x80, 0x80, // F
};

} // namespace

Chip8::Chip8() {
    // 글꼴을 메모리 0x050 번지부터 복사한다. (PC 는 헤더에서 이미 0x200 으로 정해 둠)
    std::copy(kFont.begin(), kFont.end(), memory_.begin() + kFontAddress);
}

bool Chip8::loadRom(const std::string& path) {
    // 1) 파일을 바이너리 모드로 연다. (텍스트 모드면 윈도우에서 줄바꿈 바이트가 바뀔 수 있다)
    std::ifstream file(path, std::ios::binary);
    if (!file) {
        return false; // 파일이 없거나 열 수 없음
    }

    // 2) 파일 전체를 바이트 배열로 읽는다.
    std::vector<char> data((std::istreambuf_iterator<char>(file)), std::istreambuf_iterator<char>());

    // 3) 비어 있거나, 0x200 부터 메모리 끝까지 들어가지 않으면 실패
    const std::size_t maxSize = memory_.size() - kStartAddress; // 4096 - 512 = 3584 바이트
    if (data.empty() || data.size() > maxSize) {
        return false;
    }

    // 4) 메모리 0x200 번지부터 복사
    std::copy(data.begin(), data.end(), memory_.begin() + kStartAddress);
    romSize_ = data.size();
    return true;
}

void Chip8::cycle() {
    // TODO(2단계): 메모리[PC], 메모리[PC+1] 두 바이트를 합쳐 명령어(16비트)를 만들고 PC += 2
    // TODO(3단계): 첫 4비트로 명령어 종류를 나누는 switch 를 만든다.
    //              먼저 화면에 IBM 로고를 띄우는 6개부터:
    //              00E0(화면 지우기), 1NNN(점프), 6XNN, 7XNN, ANNN, DXYN(그리기)
    // TODO(4단계): 나머지 명령어 (조건 분기, 서브루틴, 산술·비트 연산, 키 입력 등)
}

void Chip8::tickTimers() {
    // TODO(5단계): 딜레이 타이머와 사운드 타이머가 0보다 크면 1씩 줄인다
}
