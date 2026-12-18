#pragma once

#include <array>
#include <cstddef>
#include <cstdint>
#include <string>

// CHIP-8 가상 머신.
// 화면·키보드·창은 main.cpp(SDL2)가 맡고, 이 클래스는 "CPU"만 담당한다.
// TODO 표시가 있는 곳을 단계별로 직접 채워 나가면 된다. (README 의 단계 목록 참고)
class Chip8 {
public:
    static constexpr int kWidth = 64;
    static constexpr int kHeight = 32;

    Chip8();

    // ROM 파일을 메모리 0x200 번지부터 읽어 들인다. 실패하면 false.
    bool loadRom(const std::string& path);

    // 읽어 들인 ROM 크기(바이트)
    std::size_t romSize() const { return romSize_; }

    // 명령어 하나 실행: 가져오기(fetch) → 해석(decode) → 실행(execute)
    void cycle();

    // 초당 60번 불린다. 딜레이·사운드 타이머를 1씩 줄인다.
    void tickTimers();

    // 화면 픽셀: 켜짐 1, 꺼짐 0 (64 x 32, 한 줄씩 왼쪽에서 오른쪽)
    const std::array<std::uint8_t, kWidth * kHeight>& display() const { return display_; }

    // 사운드 타이머가 0보다 크면 소리가 나야 한다
    bool soundOn() const { return false; } // TODO(5단계)

    // 키패드 0x0~0xF 눌림 상태. main.cpp 가 매 프레임 채워 준다.
    std::array<bool, 16> keys{};

private:
    // 프로그램(ROM)은 0x200 번지부터 올라간다.
    // 0x000~0x1FF 는 원래 CHIP-8 해석기 자신이 쓰던 자리라 비워 둔다.
    static constexpr std::uint16_t kStartAddress = 0x200;
    // 0~F 글꼴을 넣어 두는 자리 (관례상 0x050)
    static constexpr std::uint16_t kFontAddress = 0x050;

    std::array<std::uint8_t, 4096> memory_{}; // 메모리 4KB. {} 는 전부 0으로 채운다는 뜻
    std::array<std::uint8_t, 16> v_{};        // 범용 레지스터 V0~VF (VF 는 계산 결과 표시용)
    std::uint16_t i_ = 0;                     // 인덱스 레지스터 I: 메모리 주소를 담는다
    std::uint16_t pc_ = kStartAddress;        // 프로그램 카운터: 다음에 실행할 명령어 주소

    std::array<std::uint16_t, 16> stack_{};   // 서브루틴에서 돌아올 주소를 쌓아 두는 곳
    std::uint8_t sp_ = 0;                     // 스택 포인터: 스택에 몇 개 쌓였는지

    std::uint8_t delayTimer_ = 0;             // 60Hz 로 줄어드는 타이머 (게임 속도 조절용)
    std::uint8_t soundTimer_ = 0;             // 0보다 크면 삐 소리

    std::array<std::uint8_t, kWidth * kHeight> display_{};
    std::size_t romSize_ = 0;
};
