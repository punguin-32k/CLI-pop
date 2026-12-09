[English](../README.md) | [简体中文](README.zh-CN.md) | [繁體中文](README.zh-TW.md) | [日本語](README.ja.md) | **한국어** | [Deutsch](README.de.md) | [Français](README.fr.md) | [Español](README.es.md) | [Русский](README.ru.md)

# CLI-pop

명령줄이나 배치 스크립트에서 호출할 수 있는 작은 Windows 팝업 도구입니다.

## 용도

스크립트에서 메시지를 띄우거나 "예/아니오"를 물어본 뒤 결과에 따라 분기하고 싶을 때 사용합니다. `CLI-pop`은 `MessageBoxW`를 CLI로 감싼 도구입니다. 제목과 본문을 넘기고 아이콘과 버튼을 고르면, 눌린 버튼이 종료 코드로 그대로 전달됩니다.

## 특징

- **네이티브 UTF-16** (`MessageBoxW`) — 한국어·중국어 등 유니코드 텍스트가 깨지지 않고 표시됩니다.
- **두 가지 빌드**: `msgbox.exe` (콘솔 버전, `--help` / `--dry-run` 지원) 와 `msgboxw.exe` (GUI 버전, 검은 콘솔 창 없음).
- 아이콘, 버튼 구성, 기본 버튼, 항상 위 표시 지원.
- `--timeout N` — N초 후 자동으로 닫힙니다 (종료 코드 `254`).
- 종료 코드 = 눌린 버튼. `%ERRORLEVEL%` / `$?`로 바로 판별할 수 있습니다.

## 빌드

MinGW-w64가 필요합니다 (MSYS2 UCRT64 권장). 이 디렉터리에서 명령 프롬프트를 열고:

```bat
build.bat
```

을 실행하면 `msgbox.exe`와 `msgboxw.exe`가 생성됩니다. 미리 빌드된 바이너리는 [Releases](https://github.com/punguin-32k/CLI-pop/releases)에도 첨부되어 있습니다.

## 사용법

```bat
msgbox.exe "안녕하세요"
msgbox.exe -t "확인" -i question -b yesno "계속할까요?"
msgbox.exe "제목" "본문"
msgboxw.exe -t "알림" -i info --timeout 3 "3초 후 자동으로 닫힙니다"
```

### 옵션

| 옵션 | 의미 |
|---|---|
| `-t`, `--title <s>` | 창 제목 (기본값: `提示`) |
| `-i`, `--icon <s>` | `none` / `info` / `warn` / `error` / `question` |
| `-b`, `--buttons <s>` | `ok` / `okcancel` / `yesno` / `yesnocancel` / `retrycancel` / `abortretryignore` / `canceltrycontinue` |
| `-d`, `--default <n>` | 기본 버튼 번호, 1~4 |
| `--top` | 항상 위에 표시 |
| `--timeout <s>` | N초 후 자동으로 닫기 (1~86400) |
| `--dry-run` | 파싱 결과만 출력, 팝업 없음 (콘솔 버전만) |
| `-h`, `--help` | 도움말 표시 |

`--title`을 지정하면 모든 위치 인자가 본문으로 처리됩니다. 지정하지 않으면 위치 인자 하나는 본문, 두 개는 제목 + 본문입니다.

### 종료 코드

| 코드 | 의미 |
|---|---|
| `1` | 확인 |
| `2` | 취소 |
| `3` | 중단 |
| `4` | 다시 시도 |
| `5` | 무시 |
| `6` | 예 |
| `7` | 아니오 |
| `9` | 도움말 |
| `254` | `--timeout`에 의한 자동 종료 |
| `255` | 잘못된 인자 |

### 배치 예제

```bat
@echo off
msgbox.exe -t "확인" -i question -b yesno "계속할까요?"
if %errorlevel%==6 (
  echo "예"를 눌렀습니다
) else (
  echo "아니오"를 눌렀습니다
)
```

### PowerShell 예제

```powershell
$p = Start-Process -FilePath .\msgbox.exe -ArgumentList '-t','Confirm','-i','question','-b','yesno','Continue?' -Wait -PassThru
$p.ExitCode   # 6 = 예, 7 = 아니오
```

## 인코딩 참고

명령줄 인자는 `wmain`을 통해 UTF-16으로 받아 그대로 `MessageBoxW`에 전달하므로 한국어·중국어 텍스트도 안전합니다. 콘솔 버전은 또한 `wprintf`를 UTF-8 모드 (`_setmode(_O_U8TEXT)` + `SetConsoleOutputCP(CP_UTF8)`)로 전환하므로, 파이프나 리다이렉트 시 `--help` / `--dry-run` 출력의 한글이 `??`로 깨지지 않습니다.

## 알려진 버그

솔직히 말해 현재 알고 있는 버그는 없습니다 — 아직 보고받은 적도 없습니다. 문제가 발생하면 [Issues](https://github.com/punguin-32k/CLI-pop/issues)로 알려주세요. 한 줄짜리 보고도 큰 도움이 되며, 수정까지 가장 빠른 길입니다.

## 라이선스

MIT — [LICENSE](../LICENSE)를 참고하세요.
