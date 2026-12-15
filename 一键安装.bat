@echo off
chcp 936 >nul
title LED二进制工具 - 一键安装
echo ==========================================
echo   LED二进制工具 一键安装
echo   51单片机 Keil4/Keil5 专用，免联网
echo ==========================================
echo.
set "SRC=%~dp0LED二进制工具.html"
set "DST=%USERPROFILE%\Desktop\LED二进制工具.html"
if not exist "%SRC%" (
  echo [错误] 没找到 LED二进制工具.html
  echo 请先把压缩包完整解压，再双击本文件，不要在压缩包里直接运行。
  pause
  exit /b 1
)
copy /Y "%SRC%" "%DST%" >nul
if errorlevel 1 (
  echo [错误] 复制到桌面失败，请检查桌面文件夹权限。
  pause
  exit /b 1
)
echo [完成] 工具已放到桌面：LED二进制工具.html
echo 双击桌面上的文件就能用，不需要安装其他软件。
echo.
set /p OPEN=现在打开工具吗？(Y/N) 
if /I "%OPEN%"=="Y" start "" "%DST%"
pause
