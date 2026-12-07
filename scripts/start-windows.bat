@echo off
cd /d "%~dp0\..\server"
echo Pet Studio server: open http://localhost:8080 in Chrome
start "" http://localhost:8080
node server.js
pause
