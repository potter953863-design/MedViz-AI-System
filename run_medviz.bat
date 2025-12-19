@echo off
title MedViz System Launcher
color 0A

echo ==================================================
echo       Medical Image Visualization System
echo            One-Click Startup Script
echo ==================================================
echo.

:: ----------------------------------------------------
:: 1. 启动 Python AI 后端
:: ----------------------------------------------------
echo [1/2] Starting AI Server...
echo.

:: 说明：
:: start "窗口标题" cmd /k "命令"
:: /k 表示执行完命令后保持窗口打开（方便你看报错）
:: conda activate medviz && python server/app.py 表示先激活环境再运行
start "MedViz AI Server" cmd /k "conda activate medviz && python server/app.py"

:: ----------------------------------------------------
:: 2. 等待服务器就绪
:: ----------------------------------------------------
echo Waiting for server to initialize...
:: 等待 3 秒，防止 C++ 启动太快连不上服务器
timeout /t 3 /nobreak >nul

:: ----------------------------------------------------
:: 3. 设置环境并启动 C++ 前端
:: ----------------------------------------------------
echo [2/2] Starting User Interface...
echo.

:: 【关键】临时设置 PATH，告诉电脑去哪里找 DLL
set PATH=C:\vcpkg\installed\x64-windows\bin;%PATH%

:: 启动 exe 程序
:: start "" "路径" 表示异步启动，不卡住当前的黑框
if exist "build\app\Release\medviz.exe" (
    start "" "build\app\Release\medviz.exe"
) else (
    echo [ERROR] Could not find medviz.exe!
    echo Please check if the build path is correct.
    pause
    exit
)

:: ----------------------------------------------------
:: 4. 退出启动器
:: ----------------------------------------------------
echo Done! Closing launcher...
:: 这一行会让这个黑框自动消失，只留下 Server 窗口和主界面
exit