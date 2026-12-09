[English](../README.md) | [简体中文](README.zh-CN.md) | [繁體中文](README.zh-TW.md) | [日本語](README.ja.md) | [한국어](README.ko.md) | [Deutsch](README.de.md) | **Français** | [Español](README.es.md) | [Русский](README.ru.md)

# CLI-pop

Un petit outil de fenêtre contextuelle Windows que l'on pilote depuis la ligne de commande ou un script batch.

## Pourquoi

Parfois, un script a juste besoin de dire quelque chose — ou de poser une question « Oui/Non » et d'agir selon la réponse. `CLI-pop` encapsule `MessageBoxW` dans une petite CLI : vous passez un titre et un texte, choisissez une icône et des boutons, et le bouton cliqué est directement lisible dans le code de sortie.

## Fonctionnalités

- **UTF-16 natif** (`MessageBoxW`) — le chinois et autres textes Unicode s'affichent correctement, sans problème de page de code.
- **Deux builds** : `msgbox.exe` (version console, avec `--help` / `--dry-run`) et `msgboxw.exe` (sous-système GUI, sans fenêtre console noire).
- Icônes, jeux de boutons, bouton par défaut et « toujours au premier plan ».
- `--timeout N` — fermeture automatique après N secondes (code de sortie `254`).
- Code de sortie = bouton cliqué, exploitable directement avec `%ERRORLEVEL%` / `$?`.

## Compilation

Nécessite MinGW-w64 (MSYS2 UCRT64 recommandé). Dans ce répertoire, ouvrez une invite de commande :

```bat
build.bat
```

Cela produit `msgbox.exe` et `msgboxw.exe`. Des binaires précompilés sont également joints à la page [Releases](https://github.com/punguin-32k/CLI-pop/releases).

## Utilisation

```bat
msgbox.exe "Bonjour depuis la CLI"
msgbox.exe -t "Confirmer" -i question -b yesno "Continuer ?"
msgbox.exe "Titre" "Texte"
msgboxw.exe -t "Info" -i info --timeout 3 "Fermeture automatique..."
```

### Options

| Option | Signification |
|---|---|
| `-t`, `--title <s>` | Titre de la fenêtre (par défaut : `提示`) |
| `-i`, `--icon <s>` | `none` / `info` / `warn` / `error` / `question` |
| `-b`, `--buttons <s>` | `ok` / `okcancel` / `yesno` / `yesnocancel` / `retrycancel` / `abortretryignore` / `canceltrycontinue` |
| `-d`, `--default <n>` | Numéro du bouton par défaut, 1–4 |
| `--top` | Toujours au premier plan |
| `--timeout <s>` | Fermeture après N secondes (1–86400) |
| `--dry-run` | Affiche seulement le résultat de l'analyse, sans popup (version console) |
| `-h`, `--help` | Affiche l'aide |

Avec `--title`, tous les arguments positionnels sont traités comme du texte. Sans lui, un argument = le texte, deux arguments = titre + texte.

### Codes de sortie

| Code | Signification |
|---|---|
| `1` | OK |
| `2` | Annuler |
| `3` | Abandonner |
| `4` | Réessayer |
| `5` | Ignorer |
| `6` | Oui |
| `7` | Non |
| `9` | Aide |
| `254` | Fermeture automatique par `--timeout` |
| `255` | Arguments invalides |

### Exemple batch

```bat
@echo off
msgbox.exe -t "Confirmer" -i question -b yesno "Continuer ?"
if %errorlevel%==6 (
  echo L'utilisateur a cliqué sur Oui
) else (
  echo L'utilisateur a cliqué sur Non
)
```

### Exemple PowerShell

```powershell
$p = Start-Process -FilePath .\msgbox.exe -ArgumentList '-t','Confirm','-i','question','-b','yesno','Continue?' -Wait -PassThru
$p.ExitCode   # 6 = Oui, 7 = Non
```

## À propos de l'encodage

Les arguments sont reçus via `wmain` en UTF-16 puis transmis directement à `MessageBoxW` : les textes chinois et autres textes Unicode sont donc sûrs. Dans la version console, `wprintf` passe en mode UTF-8 (`_setmode(_O_U8TEXT)` + `SetConsoleOutputCP(CP_UTF8)`) afin que `--help` et `--dry-run` ne transforment pas le chinois en `??` lors d'un redirection ou d'un pipe.

## Bogues connus

Honnêtement, nous ne connaissons aucun bug — et aucun n'a été signalé jusqu'ici. Si quelque chose ne fonctionne pas, merci de nous le dire via [Issues](https://github.com/punguin-32k/CLI-pop/issues). Même un rapport d'une ligne est utile, et c'est le chemin le plus rapide vers un correctif.

## Licence

MIT — voir [LICENSE](../LICENSE).
