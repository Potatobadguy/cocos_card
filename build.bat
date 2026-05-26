@echo off
echo ========================================
echo CardMatch 游戏构建脚本
echo ========================================

set COCOS2DX_ROOT=F:\杂碎\cocos2d-x-3.17
set PROJECT_ROOT=%~dp0

echo 1. 检查环境...
if not exist "%COCOS2DX_ROOT%\cocos\CMakeLists.txt" (
    echo 错误: cocos2d-x 路径不存在: %COCOS2DX_ROOT%
    pause
    exit /b 1
)

echo 2. 创建构建目录...
if not exist "%PROJECT_ROOT%build" mkdir "%PROJECT_ROOT%build"
cd "%PROJECT_ROOT%build"

echo 3. 运行 CMake...
cmake .. -G "Visual Studio 16 2019" -DCOCOS2DX_ROOT_PATH="%COCOS2DX_ROOT%"

if %errorlevel% neq 0 (
    echo CMake 配置失败
    pause
    exit /b 1
)

echo 4. 构建项目...
cmake --build . --config Debug

if %errorlevel% neq 0 (
    echo 构建失败
    pause
    exit /b 1
)

echo 5. 复制资源文件...
if not exist "%PROJECT_ROOT%build\bin\Debug\Resources" mkdir "%PROJECT_ROOT%build\bin\Debug\Resources"
xcopy "%PROJECT_ROOT%Resources" "%PROJECT_ROOT%build\bin\Debug\Resources" /E /I /Y

echo 6. 完成！
echo 可执行文件: %PROJECT_ROOT%build\bin\Debug\CardMatch.exe
echo 按任意键运行游戏...
pause

if exist "%PROJECT_ROOT%build\bin\Debug\CardMatch.exe" (
    "%PROJECT_ROOT%build\bin\Debug\CardMatch.exe"
) else (
    echo 错误: 可执行文件未找到
    pause
)