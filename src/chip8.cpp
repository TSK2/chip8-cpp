#include "chip8.h"

Chip8::Chip8() {
    // TODO(1단계): PC 를 0x200 으로 맞추고,
    //              0~F 글꼴(80바이트)을 메모리 앞쪽(보통 0x050)에 넣는다.
}

bool Chip8::loadRom(const std::string& path) {
    // TODO(1단계): std::ifstream 을 바이너리 모드로 열어서
    //              파일 내용을 메모리 0x200 번지부터 복사한다.
    //              파일이 없거나 너무 크면(4096 - 0x200 바이트 초과) false.
    (void)path;
    return true; // 지금은 아무것도 읽지 않고 빈 화면만 띄운다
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
