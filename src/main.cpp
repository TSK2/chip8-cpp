// 창·화면·키보드 담당 (SDL2). CHIP-8 의 동작은 chip8.cpp 에서 직접 구현한다.
#include <SDL.h>

#include <array>
#include <cstdint>
#include <cstdio>

#include "chip8.h"

namespace {

constexpr int kScale = 12;          // 64x32 화면을 12배로 키워서 보여 준다
constexpr int kCyclesPerFrame = 10; // 1프레임(1/60초)에 명령어 10개 = 약 600Hz

// CHIP-8 키패드      키보드
//   1 2 3 C          1 2 3 4
//   4 5 6 D          Q W E R
//   7 8 9 E          A S D F
//   A 0 B F          Z X C V
constexpr std::array<SDL_Scancode, 16> kKeymap = {
    SDL_SCANCODE_X, SDL_SCANCODE_1, SDL_SCANCODE_2, SDL_SCANCODE_3, // 0 1 2 3
    SDL_SCANCODE_Q, SDL_SCANCODE_W, SDL_SCANCODE_E, SDL_SCANCODE_A, // 4 5 6 7
    SDL_SCANCODE_S, SDL_SCANCODE_D, SDL_SCANCODE_Z, SDL_SCANCODE_C, // 8 9 A B
    SDL_SCANCODE_4, SDL_SCANCODE_R, SDL_SCANCODE_F, SDL_SCANCODE_V, // C D E F
};

constexpr std::uint32_t kOn = 0xFF33FF99;  // 켜진 픽셀 (ARGB)
constexpr std::uint32_t kOff = 0xFF101418; // 꺼진 픽셀

} // namespace

int main(int argc, char* argv[]) {
    if (argc < 2) {
        std::fprintf(stderr, "usage: chip8 <rom file>\n");
        return 1;
    }

    Chip8 chip8;
    if (!chip8.loadRom(argv[1])) {
        std::fprintf(stderr, "cannot load ROM: %s\n", argv[1]);
        return 1;
    }
    std::printf("ROM loaded: %zu bytes\n", chip8.romSize());
    std::fflush(stdout); // 출력이 바로 보이도록

    if (SDL_Init(SDL_INIT_VIDEO) != 0) {
        std::fprintf(stderr, "SDL_Init failed: %s\n", SDL_GetError());
        return 1;
    }

    SDL_Window* window = SDL_CreateWindow("CHIP-8", SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED,
                                          Chip8::kWidth * kScale, Chip8::kHeight * kScale, 0);
    SDL_Renderer* renderer = SDL_CreateRenderer(window, -1, SDL_RENDERER_ACCELERATED | SDL_RENDERER_PRESENTVSYNC);
    SDL_Texture* texture = SDL_CreateTexture(renderer, SDL_PIXELFORMAT_ARGB8888, SDL_TEXTUREACCESS_STREAMING,
                                             Chip8::kWidth, Chip8::kHeight);
    if (!window || !renderer || !texture) {
        std::fprintf(stderr, "SDL setup failed: %s\n", SDL_GetError());
        return 1;
    }

    std::array<std::uint32_t, Chip8::kWidth * Chip8::kHeight> pixels{};
    bool running = true;

    while (running) {
        const Uint64 frameStart = SDL_GetTicks64();

        // 1) 입력
        SDL_Event e;
        while (SDL_PollEvent(&e)) {
            if (e.type == SDL_QUIT) running = false;
            if (e.type == SDL_KEYDOWN && e.key.keysym.scancode == SDL_SCANCODE_ESCAPE) running = false;
        }
        const Uint8* state = SDL_GetKeyboardState(nullptr);
        for (int k = 0; k < 16; ++k) chip8.keys[k] = state[kKeymap[k]] != 0;

        // 2) 실행: 명령어 여러 개 + 타이머 한 번 (타이머는 60Hz)
        for (int i = 0; i < kCyclesPerFrame; ++i) chip8.cycle();
        chip8.tickTimers();

        // 3) 화면
        const auto& display = chip8.display();
        for (std::size_t i = 0; i < display.size(); ++i) pixels[i] = display[i] ? kOn : kOff;
        SDL_UpdateTexture(texture, nullptr, pixels.data(), Chip8::kWidth * sizeof(std::uint32_t));
        SDL_RenderClear(renderer);
        SDL_RenderCopy(renderer, texture, nullptr, nullptr);
        SDL_RenderPresent(renderer);

        SDL_SetWindowTitle(window, chip8.soundOn() ? "CHIP-8  [BEEP]" : "CHIP-8");

        // vsync 가 없는 환경에서도 대략 60fps 를 유지
        const Uint64 elapsed = SDL_GetTicks64() - frameStart;
        if (elapsed < 16) SDL_Delay(static_cast<Uint32>(16 - elapsed));
    }

    SDL_DestroyTexture(texture);
    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    SDL_Quit();
    return 0;
}
