# CLI-pop

A tiny Windows popup tool you can drive from the command line or batch scripts.
一个可以用命令行 / 批处理直接调用的 Windows 弹窗小工具。

## Why / 用途

Sometimes a script just needs to say something — or ask Yes/No and branch on the answer. `CLI-pop` wraps `MessageBoxW` into a small CLI: pass a title and text, pick an icon and buttons, and read the clicked button straight from the exit code.

脚本里想弹个提示，或者问一句"是/否"然后按结果分支。`CLI-pop` 把 `MessageBoxW` 包成一个命令行工具：传标题和内容，选图标与按钮，点击结果直接从退出码拿。

## Features / 特性

- **Native UTF-16** (`MessageBoxW`) — Chinese / Unicode text renders correctly, no code-page hassle.
- **Two builds**: `msgbox.exe` (console, has `--help` / `--dry-run`) and `msgboxw.exe` (GUI subsystem, no black console window).
- Icons, button sets, default button, always-on-top.
- `--timeout N` — auto-close after N seconds (exit code `254`).
- Exit code = clicked button, ready for `%ERRORLEVEL%` / `$?`.

## Build / 编译

Requires MinGW-w64 (MSYS2 UCRT64 recommended). From a command prompt in this directory:

```bat
build.bat
```

Produces `msgbox.exe` and `msgboxw.exe`. Prebuilt binaries are also attached to the [Releases](../../releases) page.

## Usage / 用法

```bat
msgbox.exe "Hello from CLI"
msgbox.exe -t "Confirm" -i question -b yesno "Continue?"
msgbox.exe "Title" "Body text"
msgboxw.exe -t "Notice" -i info --timeout 3 "Auto-closing..."
```

### Options / 参数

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

### Exit codes / 退出码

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

### Batch example / 批处理示例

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

## Note on Chinese text / 中文编码说明

Command-line arguments are received via `wmain` as UTF-16 and passed straight to `MessageBoxW`, so Chinese titles and messages are safe. For the console build, `wprintf` output is switched to UTF-8 mode (`_setmode(_O_U8TEXT)` + `SetConsoleOutputCP(CP_UTF8)`) so `--help` and `--dry-run` do not turn Chinese into `??` when piped or redirected.

命令行参数通过 `wmain` 以 UTF-16 接收，直接交给 `MessageBoxW`，中文标题和内容不会乱码。控制台版另外把 `wprintf` 切到 UTF-8 模式，保证 `--help` / `--dry-run` 的输出在管道或重定向时中文不会变成 `??`。

## License

MIT — see [LICENSE](LICENSE).
