@echo off
rem SPDX-License-Identifier: GPL-3.0-only
rem Builds Deep Fear from your own disc image: see prepare_windows.ps1 and build_game.py beside this file.
rem   scripts\prepare_windows.cmd --game "D:\Discs\Deep Fear (Europe) (Disc 1).cue" --build-root "D:\Games\DeepFear"
"%SystemRoot%\System32\WindowsPowerShell\v1.0\powershell.exe" -NoLogo -NoProfile -NonInteractive -ExecutionPolicy Bypass -File "%~dp0prepare_windows.ps1" %*
exit /b %ERRORLEVEL%
