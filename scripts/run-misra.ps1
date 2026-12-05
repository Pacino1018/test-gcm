$ErrorActionPreference = "Stop"
$clangTidy = Get-Command clang-tidy -ErrorAction SilentlyContinue
if (-not $clangTidy) {
    throw "clang-tidy is required to run MISRA C++ 2023 analysis."
}

New-Item -ItemType Directory -Path "build/misra" -Force | Out-Null
$files = Get-ChildItem src/ac,src/autosar,src/hmi -Filter *.cpp -Recurse
& $clangTidy.Source -p build ($files.FullName) |
    Tee-Object -FilePath "build/misra/cpp2023-report.txt"
