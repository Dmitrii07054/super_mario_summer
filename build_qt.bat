@echo off
set BUILD_TYPE=Ninja
set BUILD_FOLDER=build_qt
set SOURCE_FOLDER=src

if not exist %BUILD_FOLDER% mkdir %BUILD_FOLDER%
cd %BUILD_FOLDER%

set GAME_TYPE=QtGame

:: Обрати внимание на путь ..\%SOURCE_FOLDER% - именно так он находит твой CMakeLists
cmake -G %BUILD_TYPE% -DGAME_TYPE=%GAME_TYPE% ..\%SOURCE_FOLDER%
cmake --build .

cd ..