@echo off
cd /d "%~dp0"
title Edytor map
E:\Claude\tools\zenkit-venv\Scripts\python.exe edytor.py
if errorlevel 1 pause
