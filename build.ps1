$ErrorActionPreference = "Stop"
$env:PATH = "C:\msys64\ucrt64\bin;" + $env:PATH

New-Item -ItemType Directory -Force -Path build | Out-Null

Write-Host "Building Problem 1: Circle Rasterization..."
g++ -std=c++17 -Wall -Wextra -Wpedantic `
    Common/CoordinateMapper.cpp `
    Common/GridModel.cpp `
    Common/Canvas.cpp `
    Problem1_CircleRasterization/CircleRasterizer.cpp `
    Problem1_CircleRasterization/MyCanvas.cpp `
    Problem1_CircleRasterization/main.cpp `
    -o build/Problem1_CircleRasterization.exe `
    -lfreeglut -lopengl32 -lglu32

Write-Host "Building Problem 2: Best-Fit Circle (+ Extra Credit Ellipse)..."
g++ -std=c++17 -Wall -Wextra -Wpedantic `
    Common/CoordinateMapper.cpp `
    Common/GridModel.cpp `
    Common/Canvas.cpp `
    Problem2_BestFitCircle/CircleFitter.cpp `
    Problem2_BestFitCircle/EllipseFitter.cpp `
    Problem2_BestFitCircle/MyCanvas.cpp `
    Problem2_BestFitCircle/main.cpp `
    -o build/Problem2_BestFitCircle.exe `
    -lfreeglut -lopengl32 -lglu32

Write-Host "Building Algorithm Unit Tests..."
g++ -std=c++17 -Wall -Wextra -Wpedantic `
    Common/CoordinateMapper.cpp `
    Common/GridModel.cpp `
    Problem1_CircleRasterization/CircleRasterizer.cpp `
    Problem2_BestFitCircle/CircleFitter.cpp `
    Problem2_BestFitCircle/EllipseFitter.cpp `
    tests/AlgorithmTests.cpp `
    -o build/AlgorithmTests.exe

Write-Host "Build completed successfully."

