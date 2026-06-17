@echo off
pushd "%~dp0"
if not exist build mkdir build
g++ -std=c++17 src/main.cpp src/server.cpp src/http_parser.cpp src/response.cpp src/thread_pool.cpp -o build/server.exe -lws2_32
if %ERRORLEVEL% EQU 0 (
    echo Build successful! Output: build\server.exe
) else (
    echo Build failed.
)
popd

