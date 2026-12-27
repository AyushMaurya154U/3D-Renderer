
g++ test.cpp -o test.exe `
  -IC:\VulkanSDK\1.4.363.1\Include `
  -LC:\VulkanSDK\1.4.363.1\Lib `
  -lglfw3 -lvulkan-1

if ($LASTEXITCODE -eq 0) {
    .\test.exe
}