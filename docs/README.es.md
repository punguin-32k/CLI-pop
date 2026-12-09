[English](../README.md) | [简体中文](README.zh-CN.md) | [繁體中文](README.zh-TW.md) | [日本語](README.ja.md) | [한국어](README.ko.md) | [Deutsch](README.de.md) | [Français](README.fr.md) | **Español** | [Русский](README.ru.md)

# CLI-pop

Una pequeña herramienta de ventana emergente para Windows que se controla desde la línea de comandos o scripts por lotes.

## ¿Por qué?

A veces un script solo necesita decir algo — o preguntar «¿Sí/No?» y actuar según la respuesta. `CLI-pop` envuelve `MessageBoxW` en una pequeña CLI: pasas un título y un texto, eliges un icono y los botones, y el botón pulsado se lee directamente del código de salida.

## Características

- **UTF-16 nativo** (`MessageBoxW`) — el texto chino y otros textos Unicode se muestran correctamente, sin problemas de página de códigos.
- **Dos compilaciones**: `msgbox.exe` (consola, con `--help` / `--dry-run`) y `msgboxw.exe` (subsistema GUI, sin ventana de consola negra).
- Iconos, conjuntos de botones, botón predeterminado y «siempre encima».
- `--timeout N` — se cierra automáticamente tras N segundos (código de salida `254`).
- Código de salida = botón pulsado, listo para `%ERRORLEVEL%` / `$?`.

## Compilación

Requiere MinGW-w64 (se recomienda MSYS2 UCRT64). En este directorio, abre un símbolo del sistema:

```bat
build.bat
```

Genera `msgbox.exe` y `msgboxw.exe`. También hay binarios compilados en la página de [Releases](https://github.com/punguin-32k/CLI-pop/releases).

## Uso

```bat
msgbox.exe "Hola desde la CLI"
msgbox.exe -t "Confirmar" -i question -b yesno "¿Continuar?"
msgbox.exe "Título" "Texto"
msgboxw.exe -t "Aviso" -i info --timeout 3 "Se cierra automáticamente..."
```

### Opciones

| Opción | Significado |
|---|---|
| `-t`, `--title <s>` | Título de la ventana (por defecto: `提示`) |
| `-i`, `--icon <s>` | `none` / `info` / `warn` / `error` / `question` |
| `-b`, `--buttons <s>` | `ok` / `okcancel` / `yesno` / `yesnocancel` / `retrycancel` / `abortretryignore` / `canceltrycontinue` |
| `-d`, `--default <n>` | Índice del botón predeterminado, 1–4 |
| `--top` | Siempre encima |
| `--timeout <s>` | Cerrar tras N segundos (1–86400) |
| `--dry-run` | Solo imprime el resultado del análisis, sin ventana (solo versión consola) |
| `-h`, `--help` | Muestra la ayuda |

Con `--title`, todos los argumentos posicionales se tratan como texto. Sin él, un argumento = texto, dos argumentos = título + texto.

### Códigos de salida

| Código | Significado |
|---|---|
| `1` | Aceptar |
| `2` | Cancelar |
| `3` | Abortar |
| `4` | Reintentar |
| `5` | Ignorar |
| `6` | Sí |
| `7` | No |
| `9` | Ayuda |
| `254` | Cerrado automáticamente por `--timeout` |
| `255` | Argumentos inválidos |

### Ejemplo por lotes

```bat
@echo off
msgbox.exe -t "Confirmar" -i question -b yesno "¿Continuar?"
if %errorlevel%==6 (
  echo El usuario pulsó Sí
) else (
  echo El usuario pulsó No
)
```

### Ejemplo con PowerShell

```powershell
$p = Start-Process -FilePath .\msgbox.exe -ArgumentList '-t','Confirm','-i','question','-b','yesno','Continue?' -Wait -PassThru
$p.ExitCode   # 6 = Sí, 7 = No
```

## Nota sobre la codificación

Los argumentos se reciben mediante `wmain` como UTF-16 y se pasan directamente a `MessageBoxW`, así que el texto chino y otros textos Unicode son seguros. En la versión de consola, `wprintf` se cambia a modo UTF-8 (`_setmode(_O_U8TEXT)` + `SetConsoleOutputCP(CP_UTF8)`) para que `--help` y `--dry-run` no conviertan el chino en `??` al redirigir la salida.

## Errores conocidos

Sinceramente, no conocemos ningún error — y todavía no se ha informado de ninguno. Si algo falla, cuéntanoslo mediante [Issues](https://github.com/punguin-32k/CLI-pop/issues). Un informe de una sola línea ya ayuda mucho, y es la vía más rápida para obtener una corrección.

## Licencia

MIT — consulta [LICENSE](../LICENSE).
