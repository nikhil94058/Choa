@echo off
echo Running Cheetah Optimization...
.\choa.exe
if %errorlevel% neq 0 (
    echo Error running choa.exe
    pause
    exit /b
)
echo Starting local server...
start http://localhost:8000/visualize.html
python -m http.server 8000
