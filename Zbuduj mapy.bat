@echo off
chcp 65001 >nul
cd /d "%~dp0"
title Bitwa o Bariere - budowanie mapy
set PYTHONIOENCODING=utf-8
E:\Claude\tools\zenkit-venv\Scripts\python.exe edytor.py
if errorlevel 1 pause
