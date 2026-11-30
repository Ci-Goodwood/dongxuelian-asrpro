@echo off
rem Fully unattended: build + pack + flash, no pause, no key wait
cd /d "%~dp0"
call build.bat
cd /d "%~dp0"
if not exist "user_code\[0]code.bin" (
  echo BUILD_FAIL
  exit /b 1
)
set /a n=0
:retry
makebin.exe < nul
if %errorlevel%==0 goto ok
set /a n+=1
if %n% geq 10 goto fail
ping -n 4 127.0.0.1 >nul
goto retry
:ok
echo FLASH_OK
exit /b 0
:fail
echo FLASH_FAIL_NEED_RESET
exit /b 1