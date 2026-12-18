#pragma once

#include <array>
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
    std::array<std::uint8_t, kWidth * kHeight> display_{};

    // TODO(1단계): CHIP-8 의 상태를 여기에 선언한다.
    //   - 메모리 4KB (4096 바이트)
    //   - 범용 레지스터 V0~VF (16개, 8비트)
    //   - 인덱스 레지스터 I (16비트), 프로그램 카운터 PC (16비트)
    //   - 스택 (16단계) 과 스택 포인터
    //   - 딜레이 타이머, 사운드 타이머 (8비트)
};
