[English](../README.md) | [简体中文](README.zh-CN.md) | **繁體中文** | [日本語](README.ja.md) | [한국어](README.ko.md) | [Deutsch](README.de.md) | [Français](README.fr.md) | [Español](README.es.md) | [Русский](README.ru.md)

# CLI-pop

一個可以由命令列 / 批次處理直接呼叫的 Windows 彈出視窗小工具。

## 用途

批次腳本裡想彈個提示，或者問一句「是/否」再依結果分支。`CLI-pop` 把 `MessageBoxW` 包成一個命令列工具：傳入標題與內容，選擇圖示與按鈕，點擊結果直接從結束代碼取得。

## 特性

- **原生 UTF-16**（`MessageBoxW`）—— 中文等 Unicode 文字顯示正常，不受字碼頁影響。
- **兩種版本**：`msgbox.exe`（主控台版，附 `--help` / `--dry-run`）與 `msgboxw.exe`（GUI 版，不會出現黑色主控台視窗）。
- 支援圖示、按鈕組合、預設按鈕、視窗置頂。
- `--timeout N` —— N 秒後自動關閉（結束代碼 `254`）。
- 結束代碼 = 點擊的按鈕，可直接用 `%ERRORLEVEL%` / `$?` 判斷。

## 編譯

需要 MinGW-w64（建議 MSYS2 UCRT64）。在本目錄開啟命令提示字元：

```bat
build.bat
```

會產生 `msgbox.exe` 與 `msgboxw.exe`。也可以直接從 [Releases](https://github.com/punguin-32k/CLI-pop/releases) 下載編譯好的執行檔。

## 用法

```bat
msgbox.exe "內容"
msgbox.exe -t "確認" -i question -b yesno "繼續嗎？"
msgbox.exe "標題" "內文"
msgboxw.exe -t "提示" -i info --timeout 3 "3 秒後自動關閉"
```

### 參數

| 參數 | 說明 |
|---|---|
| `-t`, `--title <s>` | 視窗標題（預設：`提示`） |
| `-i`, `--icon <s>` | `none` / `info` / `warn` / `error` / `question` |
| `-b`, `--buttons <s>` | `ok` / `okcancel` / `yesno` / `yesnocancel` / `retrycancel` / `abortretryignore` / `canceltrycontinue` |
| `-d`, `--default <n>` | 預設按鈕序號，1–4 |
| `--top` | 視窗置頂 |
| `--timeout <s>` | N 秒後自動關閉（1–86400） |
| `--dry-run` | 只印出解析結果，不彈窗（僅主控台版） |
| `-h`, `--help` | 顯示說明 |

使用 `--title` 時，所有位置參數都當作內文；未使用時，一個位置參數是內文，兩個位置參數是標題 + 內文。

### 結束代碼

| 結束代碼 | 含義 |
|---|---|
| `1` | 確定 |
| `2` | 取消 |
| `3` | 終止 |
| `4` | 重試 |
| `5` | 忽略 |
| `6` | 是 |
| `7` | 否 |
| `9` | 說明 |
| `254` | 由 `--timeout` 自動關閉 |
| `255` | 參數錯誤 |

### 批次處理範例

```bat
@echo off
msgbox.exe -t "確認" -i question -b yesno "繼續嗎？"
if %errorlevel%==6 (
  echo 使用者點了「是」
) else (
  echo 使用者點了「否」
)
```

### PowerShell 範例

```powershell
$p = Start-Process -FilePath .\msgbox.exe -ArgumentList '-t','Confirm','-i','question','-b','yesno','Continue?' -Wait -PassThru
$p.ExitCode   # 6 = 是，7 = 否
```

## 編碼說明

命令列參數透過 `wmain` 以 UTF-16 接收，直接交給 `MessageBoxW`，中文標題與內容不會亂碼。主控台版另外把 `wprintf` 切到 UTF-8 模式，確保 `--help` / `--dry-run` 的輸出在管線或重新導向時中文不會變成 `??`。

## 已知問題

老實說，我們目前不知道有什麼 bug —— 也還沒有人回報過。如果你遇到問題，請透過 [Issues](https://github.com/punguin-32k/CLI-pop/issues) 告訴我們。哪怕只有一句話的回報也很有幫助，而且這是最快拿到修正的方式。

## 授權

MIT —— 詳見 [LICENSE](../LICENSE)。
