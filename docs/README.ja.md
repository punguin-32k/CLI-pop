[English](../README.md) | [简体中文](README.zh-CN.md) | [繁體中文](README.zh-TW.md) | **日本語** | [한국어](README.ko.md) | [Deutsch](README.de.md) | [Français](README.fr.md) | [Español](README.es.md) | [Русский](README.ru.md)

# CLI-pop

コマンドラインやバッチスクリプトから呼び出せる、小さな Windows ポップアップツールです。

## 用途

スクリプトで何かを知らせたい、あるいは「はい／いいえ」を尋ねて結果で分岐したい——そんなときに使います。`CLI-pop` は `MessageBoxW` を CLI としてラップしました。タイトルと本文を渡し、アイコンとボタンを選び、押されたボタンは終了コードとしてそのまま読めます。

## 特徴

- **ネイティブ UTF-16**（`MessageBoxW`）— 日本語・中国語などの Unicode テキストが文字化けせず表示されます。
- **2 種類のビルド**：`msgbox.exe`（コンソール版、`--help` / `--dry-run` 対応）と `msgboxw.exe`（GUI 版、黒いコンソール窗口なし）。
- アイコン、ボタンの種類、デフォルトボタン、最前面表示に対応。
- `--timeout N` — N 秒後に自動的に閉じます（終了コード `254`）。
- 終了コード = 押されたボタン。`%ERRORLEVEL%` / `$?` でそのまま判定できます。

## ビルド

MinGW-w64 が必要です（MSYS2 UCRT64 を推奨）。このディレクトリでコマンドプロンプトを開き：

```bat
build.bat
```

を実行すると `msgbox.exe` と `msgboxw.exe` が生成されます。ビルド済みバイナリは [Releases](https://github.com/punguin-32k/CLI-pop/releases) にも添付しています。

## 使い方

```bat
msgbox.exe "こんにちは"
msgbox.exe -t "確認" -i question -b yesno "続けますか？"
msgbox.exe "タイトル" "本文"
msgboxw.exe -t "通知" -i info --timeout 3 "3 秒で自動的に閉じます"
```

### オプション

| オプション | 意味 |
|---|---|
| `-t`, `--title <s>` | ウィンドウタイトル（既定：`提示`） |
| `-i`, `--icon <s>` | `none` / `info` / `warn` / `error` / `question` |
| `-b`, `--buttons <s>` | `ok` / `okcancel` / `yesno` / `yesnocancel` / `retrycancel` / `abortretryignore` / `canceltrycontinue` |
| `-d`, `--default <n>` | デフォルトボタンの番号、1～4 |
| `--top` | 常に最前面に表示 |
| `--timeout <s>` | N 秒後に自動的に閉じる（1～86400） |
| `--dry-run` | 解析結果のみ表示、ポップアップなし（コンソール版のみ） |
| `-h`, `--help` | ヘルプを表示 |

`--title` を指定した場合、位置引数はすべて本文として扱われます。指定しない場合、位置引数 1 つなら本文、2 つならタイトル + 本文です。

### 終了コード

| コード | 意味 |
|---|---|
| `1` | OK |
| `2` | キャンセル |
| `3` | 中止 |
| `4` | 再試行 |
| `5` | 無視 |
| `6` | はい |
| `7` | いいえ |
| `9` | ヘルプ |
| `254` | `--timeout` による自動終了 |
| `255` | 引数エラー |

### バッチの例

```bat
@echo off
msgbox.exe -t "確認" -i question -b yesno "続けますか？"
if %errorlevel%==6 (
  echo 「はい」が押されました
) else (
  echo 「いいえ」が押されました
)
```

### PowerShell の例

```powershell
$p = Start-Process -FilePath .\msgbox.exe -ArgumentList '-t','Confirm','-i','question','-b','yesno','Continue?' -Wait -PassThru
$p.ExitCode   # 6 = はい、7 = いいえ
```

## 文字コードについて

コマンドライン引数は `wmain` で UTF-16 として受け取り、そのまま `MessageBoxW` に渡すため、日本語や中国語のテキストも安全です。コンソール版ではさらに `wprintf` を UTF-8 モード（`_setmode(_O_U8TEXT)` と `SetConsoleOutputCP(CP_UTF8)`）に切り替えているため、パイプやリダイレクト時に `--help` / `--dry-run` の出力が `??` に化けることはありません。

## 既知の不具合

正直に言うと、現在把握しているバグはありません — これまでに報告も受けていません。もし不具合を見つけたら、[Issues](https://github.com/punguin-32k/CLI-pop/issues) からお知らせください。一行だけの報告でも大助かりですし、修正への一番近い道です。

## ライセンス

MIT — [LICENSE](../LICENSE) を参照してください。
