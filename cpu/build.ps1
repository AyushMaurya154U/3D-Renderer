Write-Host "Building renderer..." -ForegroundColor Cyan

g++ main.cpp tgaimage.cpp -o renderer.exe -std=c++17

if ($LASTEXITCODE -ne 0) {
    Write-Host "Build failed!" -ForegroundColor Red
    exit 1
}

Write-Host "Build successful!" -ForegroundColor Green

Write-Host "Running renderer..." -ForegroundColor Cyan
.\renderer.exe

if ($LASTEXITCODE -ne 0) {
    Write-Host "Execution failed!" -ForegroundColor Red
    exit 1
}

Write-Host "Opening framebuffer.tga..." -ForegroundColor Cyan
Start-Process framebuffer.tga
