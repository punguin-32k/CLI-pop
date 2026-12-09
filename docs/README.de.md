[English](../README.md) | [简体中文](README.zh-CN.md) | [繁體中文](README.zh-TW.md) | [日本語](README.ja.md) | [한국어](README.ko.md) | **Deutsch** | [Français](README.fr.md) | [Español](README.es.md) | [Русский](README.ru.md)

# CLI-pop

Ein kleines Windows-Popup-Tool, das sich über die Kommandozeile oder Batch-Skripte steuern lässt.

## Zweck

Manchmal muss ein Skript einfach etwas sagen — oder „Ja/Nein" fragen und je nach Antwort verzweigen. `CLI-pop` verpackt `MessageBoxW` als kleines CLI: Titel und Text übergeben, Symbol und Buttons wählen, und der gedrückte Button steht direkt im Exit-Code.

## Funktionen

- **Natives UTF-16** (`MessageBoxW`) — chinesische und andere Unicode-Texte werden korrekt dargestellt, keine Codepage-Probleme.
- **Zwei Builds**: `msgbox.exe` (Konsolenversion, mit `--help` / `--dry-run`) und `msgboxw.exe` (GUI-Subsystem, kein schwarzes Konsolenfenster).
- Symbole, Button-Sätze, Standardbutton und „immer im Vordergrund".
- `--timeout N` — schließt sich nach N Sekunden automatisch (Exit-Code `254`).
- Exit-Code = gedrückter Button, direkt auslesbar mit `%ERRORLEVEL%` / `$?`.

## Build

MinGW-w64 erforderlich (MSYS2 UCRT64 empfohlen). In diesem Verzeichnis eine Eingabeaufforderung öffnen:

```bat
build.bat
```

Erzeugt `msgbox.exe` und `msgboxw.exe`. Fertige Binärdateien finden sich auch unter [Releases](https://github.com/punguin-32k/CLI-pop/releases).

## Verwendung

```bat
msgbox.exe "Hallo von der Kommandozeile"
msgbox.exe -t "Bestätigen" -i question -b yesno "Fortfahren?"
msgbox.exe "Titel" "Inhalt"
msgboxw.exe -t "Hinweis" -i info --timeout 3 "Schließt sich automatisch..."
```

### Optionen

| Option | Bedeutung |
|---|---|
| `-t`, `--title <s>` | Fenstertitel (Standard: `提示`) |
| `-i`, `--icon <s>` | `none` / `info` / `warn` / `error` / `question` |
| `-b`, `--buttons <s>` | `ok` / `okcancel` / `yesno` / `yesnocancel` / `retrycancel` / `abortretryignore` / `canceltrycontinue` |
| `-d`, `--default <n>` | Nummer des Standardbuttons, 1–4 |
| `--top` | Immer im Vordergrund |
| `--timeout <s>` | Nach N Sekunden automatisch schließen (1–86400) |
| `--dry-run` | Nur Pars-Ergebnis ausgeben, kein Popup (nur Konsolenversion) |
| `-h`, `--help` | Hilfe anzeigen |

Mit `--title` werden alle Positionsargumente als Text behandelt. Ohne `--title` bedeutet ein Positionsargument = Text, zwei Argumente = Titel + Text.

### Exit-Codes

| Code | Bedeutung |
|---|---|
| `1` | OK |
| `2` | Abbrechen |
| `3` | Abbruch |
| `4` | Wiederholen |
| `5` | Ignorieren |
| `6` | Ja |
| `7` | Nein |
| `9` | Hilfe |
| `254` | Automatisch geschlossen durch `--timeout` |
| `255` | Ungültige Argumente |

### Batch-Beispiel

```bat
@echo off
msgbox.exe -t "Bestätigen" -i question -b yesno "Fortfahren?"
if %errorlevel%==6 (
  echo Benutzer hat Ja geklickt
) else (
  echo Benutzer hat Nein geklickt
)
```

### PowerShell-Beispiel

```powershell
$p = Start-Process -FilePath .\msgbox.exe -ArgumentList '-t','Confirm','-i','question','-b','yesno','Continue?' -Wait -PassThru
$p.ExitCode   # 6 = Ja, 7 = Nein
```

## Hinweis zur Kodierung

Kommandozeilenargumente werden über `wmain` als UTF-16 empfangen und direkt an `MessageBoxW` übergeben, daher sind chinesische und andere Unicode-Texte sicher. In der Konsolenversion wird `wprintf` zusätzlich auf UTF-8 umgestellt (`_setmode(_O_U8TEXT)` + `SetConsoleOutputCP(CP_UTF8)`), damit `--help` und `--dry-run` bei Pipe-Umleitung nicht zu `??` werden.

## Bekannte Fehler

Ehrlich gesagt wissen wir von keinen Bugs — bisher wurde auch nichts gemeldet. Falls doch etwas nicht funktioniert, schreib uns bitte über [Issues](https://github.com/punguin-32k/CLI-pop/issues). Schon ein kurzer Hinweis hilft, und das ist der schnellste Weg zu einer Korrektur.

## Lizenz

MIT — siehe [LICENSE](../LICENSE).
