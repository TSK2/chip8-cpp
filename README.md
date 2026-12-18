# chip8-cpp

C++ 를 배우면서 직접 만드는 **CHIP-8 에뮬레이터**입니다.

CHIP-8 은 1970년대에 만들어진 아주 작은 가상 머신입니다. 메모리 4KB, 레지스터 16개, 명령어 35개, 64×32 흑백 화면이 전부라서
에뮬레이터 만들기 입문용으로 가장 많이 추천됩니다.

> 창·화면·키보드(SDL2)와 빌드 설정만 준비되어 있고, **CHIP-8 의 동작(`src/chip8.cpp`)은 단계별로 직접 구현**합니다.

## 단계

| 단계 | 할 일 | 확인 방법 |
|---|---|---|
| 1 | 메모리·레지스터·스택 선언, 글꼴, ROM 읽기 | ROM 크기를 출력해 보기 |
| 2 | 명령어 가져오기(fetch): 2바이트 → 16비트, PC += 2 | 명령어를 16진수로 출력해 보기 |
| 3 | 명령어 6개: `00E0` `1NNN` `6XNN` `7XNN` `ANNN` `DXYN` | **IBM 로고** ROM 이 화면에 뜸 |
| 4 | 나머지 명령어 (분기, 서브루틴, 산술·비트 연산, `FX__`) | 테스트 ROM 통과 |
| 5 | 타이머·소리, 키 입력 (`EX9E` `EXA1` `FX0A`) | 게임 ROM (예: Pong, Tetris) 플레이 |

진행 상황은 [Issues](../../issues) 에서 단계별로 관리합니다.

## 빌드 (Windows)

준비물: Visual Studio 2022 ("C++를 사용한 데스크톱 개발" 포함). SDL2 는 처음 빌드할 때 자동으로 받아 함께 빌드합니다(1~2분).

- **Visual Studio**: `파일 → 열기 → 폴더` 로 이 폴더를 열고, 위쪽에서 `chip8.exe` 를 골라 실행
- **명령줄**: `build.bat` 실행 → `build\debug\chip8.exe <ROM 파일>`

macOS 에서는 `brew install cmake ninja` 후 `cmake --preset debug && cmake --build --preset debug`.

키: CHIP-8 키패드(0~F)는 키보드 왼쪽 `1 2 3 4 / Q W E R / A S D F / Z X C V` 에 대응, `Esc` 로 종료.

## 참고 자료

- [Cowgod's CHIP-8 Technical Reference](http://devernay.free.fr/hacks/chip8/C8TECH10.HTM) — 명령어 명세
- [Guide to making a CHIP-8 emulator (Tobias V. Langhoff)](https://tobiasvl.github.io/blog/write-a-chip-8-emulator/) — 코드 없이 개념만 설명하는 안내서
- [Timendus/chip8-test-suite](https://github.com/Timendus/chip8-test-suite) — IBM 로고, 명령어 테스트 ROM

ROM 파일은 저장소에 넣지 않습니다(`.gitignore`). 위 테스트 모음에서 받아 사용하세요.

## 라이선스

[MIT](LICENSE)
