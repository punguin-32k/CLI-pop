[English](../README.md) | **简体中文** | [繁體中文](README.zh-TW.md) | [日本語](README.ja.md) | [한국어](README.ko.md) | [Deutsch](README.de.md) | [Français](README.fr.md) | [Español](README.es.md) | [Русский](README.ru.md)

# CLI-pop

一个可以用命令行 / 批处理直接调用的 Windows 弹窗小工具。

## 用途

脚本里想弹个提示，或者问一句"是/否"然后按结果分支。`CLI-pop` 把 `MessageBoxW` 包成一个命令行工具：传标题和内容，选图标与按钮，点击结果直接从退出码拿。

## 特性

- **原生 UTF-16**（`MessageBoxW`）—— 中文等 Unicode 文本显示正常，不受代码页影响。
- **两个版本**：`msgbox.exe`（控制台版，带 `--help` / `--dry-run`）和 `msgboxw.exe`（GUI 版，无黑色控制台窗口）。
- 支持图标、按钮组合、默认按钮、窗口置顶。
- `--timeout N` —— N 秒后自动关闭（退出码 `254`）。
- 退出码 = 点击的按钮，可直接用 `%ERRORLEVEL%` / `$?` 判断。

## 编译

需要 MinGW-w64（推荐 MSYS2 UCRT64）。在本目录打开命令提示符：

```bat
build.bat
```

会生成 `msgbox.exe` 和 `msgboxw.exe`。也可以直接从 [Releases](https://github.com/punguin-32k/CLI-pop/releases) 下载编译好的二进制。

## 用法

```bat
msgbox.exe "内容"
msgbox.exe -t "确认" -i question -b yesno "继续吗？"
msgbox.exe "标题" "正文"
msgboxw.exe -t "提示" -i info --timeout 3 "3 秒后自动关闭"
```

### 参数

| 参数 | 说明 |
|---|---|
| `-t`, `--title <s>` | 窗口标题（默认：`提示`） |
| `-i`, `--icon <s>` | `none` / `info` / `warn` / `error` / `question` |
| `-b`, `--buttons <s>` | `ok` / `okcancel` / `yesno` / `yesnocancel` / `retrycancel` / `abortretryignore` / `canceltrycontinue` |
| `-d`, `--default <n>` | 默认按钮序号，1–4 |
| `--top` | 窗口置顶 |
| `--timeout <s>` | N 秒后自动关闭（1–86400） |
| `--dry-run` | 只打印解析结果，不弹窗（仅控制台版） |
| `-h`, `--help` | 显示帮助 |

使用 `--title` 时，所有位置参数都当作正文；不使用 `--title` 时，一个位置参数是正文，两个位置参数是标题 + 正文。

### 退出码

| 退出码 | 含义 |
|---|---|
| `1` | 确定 |
| `2` | 取消 |
| `3` | 终止 |
| `4` | 重试 |
| `5` | 忽略 |
| `6` | 是 |
| `7` | 否 |
| `9` | 帮助 |
| `254` | 由 `--timeout` 自动关闭 |
| `255` | 参数错误 |

### 批处理示例

```bat
@echo off
msgbox.exe -t "确认" -i question -b yesno "继续吗？"
if %errorlevel%==6 (
  echo 用户点了“是”
) else (
  echo 用户点了“否”
)
```

### PowerShell 示例

```powershell
$p = Start-Process -FilePath .\msgbox.exe -ArgumentList '-t','Confirm','-i','question','-b','yesno','Continue?' -Wait -PassThru
$p.ExitCode   # 6 = 是，7 = 否
```

## 编码说明

命令行参数通过 `wmain` 以 UTF-16 接收，直接交给 `MessageBoxW`，中文标题和内容不会乱码。控制台版另外把 `wprintf` 切到 UTF-8 模式，保证 `--help` / `--dry-run` 的输出在管道或重定向时中文不会变成 `??`。

## 已知问题

老实说，我们目前不知道有什么 bug —— 暂时也没有人反馈过。如果你遇到问题，请通过 [Issues](https://github.com/punguin-32k/CLI-pop/issues) 告诉我们。哪怕只有一句话的反馈也很有帮助，而且这是最快拿到修复的方式。

## 许可

MIT —— 见 [LICENSE](../LICENSE)。
