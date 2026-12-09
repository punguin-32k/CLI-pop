**English** | [简体中文](docs/README.zh-CN.md) | [繁體中文](docs/README.zh-TW.md) | [日本語](docs/README.ja.md) | [한국어](docs/README.ko.md) | [Deutsch](docs/README.de.md) | [Français](docs/README.fr.md) | [Español](docs/README.es.md) | [Русский](docs/README.ru.md)

# CLI-pop

A tiny Windows popup tool you can drive from the command line or batch scripts.

## Why

Sometimes a script just needs to say something — or ask Yes/No and branch on the answer. `CLI-pop` wraps `MessageBoxW` into a small CLI: pass a title and text, pick an icon and buttons, and read the clicked button straight from the exit code.

## Features

- **Native UTF-16** (`MessageBoxW`) — Chinese / Unicode text renders correctly, no code-page hassle.
- **Two builds**: `msgbox.exe` (console, has `--help` / `--dry-run`) and `msgboxw.exe` (GUI subsystem, no black console window).
- Icons, button sets, default button, always-on-top.
- `--timeout N` — auto-close after N seconds (exit code `254`).
- Exit code = clicked button, ready for `%ERRORLEVEL%` / `$?`.

## Build

Requires MinGW-w64 (MSYS2 UCRT64 recommended). From a command prompt in this directory:

```bat
build.bat
```

Produces `msgbox.exe` and `msgboxw.exe`. Prebuilt binaries are also attached to the [Releases](https://github.com/punguin-32k/CLI-pop/releases) page.

## Usage

```bat
msgbox.exe "Hello from CLI"
msgbox.exe -t "Confirm" -i question -b yesno "Continue?"
msgbox.exe "Title" "Body text"
msgboxw.exe -t "Notice" -i info --timeout 3 "Auto-closing..."
```

### Options

| Option | Meaning |
|---|---|
| `-t`, `--title <s>` | Window title (default: `提示`) |
| `-i`, `--icon <s>` | `none` / `info` / `warn` / `error` / `question` |
| `-b`, `--buttons <s>` | `ok` / `okcancel` / `yesno` / `yesnocancel` / `retrycancel` / `abortretryignore` / `canceltrycontinue` |
| `-d`, `--default <n>` | Default button index, 1–4 |
| `--top` | Always on top |
| `--timeout <s>` | Auto-close after N seconds (1–86400) |
| `--dry-run` | Print parsed options, no popup (console build) |
| `-h`, `--help` | Show help |

With `--title`, all positional arguments are treated as body text. Without it, one positional = body, two positionals = title + body.

### Exit codes

| Code | Meaning |
|---|---|
| `1` | OK |
| `2` | Cancel |
| `3` | Abort |
| `4` | Retry |
| `5` | Ignore |
| `6` | Yes |
| `7` | No |
| `9` | Help |
| `254` | Auto-closed by `--timeout` |
| `255` | Bad arguments |

### Batch example

```bat
@echo off
msgbox.exe -t "Confirm" -i question -b yesno "Continue?"
if %errorlevel%==6 (
  echo User clicked Yes
) else (
  echo User clicked No
)
```

### PowerShell example

```powershell
$p = Start-Process -FilePath .\msgbox.exe -ArgumentList '-t','Confirm','-i','question','-b','yesno','Continue?' -Wait -PassThru
$p.ExitCode   # 6 = Yes, 7 = No
```

## Encoding note

Command-line arguments are received via `wmain` as UTF-16 and passed straight to `MessageBoxW`, so Chinese and other Unicode text is safe. For the console build, `wprintf` output is switched to UTF-8 mode (`_setmode(_O_U8TEXT)` + `SetConsoleOutputCP(CP_UTF8)`) so `--help` and `--dry-run` do not turn Chinese into `??` when piped or redirected.

## Known issues

We honestly don't know of any bugs — none have been reported so far. If something breaks, please tell us via [Issues](https://github.com/punguin-32k/CLI-pop/issues). Even a one-line report helps, and it is the fastest way to get a fix.

## License

MIT — see [LICENSE](LICENSE).
