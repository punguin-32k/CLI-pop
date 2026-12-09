@echo off
echo === 1. simple popup (press OK) ===
msgbox.exe "Hello from CLI"
echo exit=%errorlevel%

echo.
echo === 2. title + question + Yes/No (with icon) ===
msgbox.exe -t "Confirm" -i question -b yesno "Continue?"
echo exit=%errorlevel%  (6=Yes 7=No)

echo.
echo === 3. auto close after 3 seconds (no click needed) ===
msgbox.exe -t "Notice" -i info --timeout 3 "This closes by itself."
echo exit=%errorlevel%  (254=timeout)

echo.
echo === 4. dry-run: inspect parsing, no popup ===
msgbox.exe --dry-run -t "Title" -i error -b yesnocancel -d 2 --top "Body text"
