@echo off
rem compilar.bat port PASTA_BUILD | recomp PASTA_FONTE PASTA_BUILD
setlocal
for /f "usebackq delims=" %%i in (`"%ProgramFiles(x86)%\Microsoft Visual Studio\Installer\vswhere.exe" -latest -property installationPath`) do set "VS=%%i"
if "%~1"=="recomp" goto recomp
call "%VS%\VC\Auxiliary\Build\vcvars32.bat" >nul 2>nul || exit /b 1
cmake -S "%~dp0..\.." -B "%~2" -G Ninja -DCMAKE_BUILD_TYPE=Release -DRR_COMPARE=ON || exit /b 1
cmake --build "%~2"
exit /b %errorlevel%
:recomp
call "%VS%\VC\Auxiliary\Build\vcvars64.bat" >nul 2>nul || exit /b 1
cmake -S "%~2" -B "%~3" -G Ninja -DCMAKE_BUILD_TYPE=RelWithDebInfo -DPSX_DEBUG_TOOLS=ON "-DCMAKE_C_FLAGS_RELWITHDEBINFO=/O2 /Ob1 /DNDEBUG" "-DCMAKE_CXX_FLAGS_RELWITHDEBINFO=/O2 /Ob1 /DNDEBUG" || exit /b 1
cmake --build "%~3" --target psx-runtime -j 4
exit /b %errorlevel%
