# Monta dist\portsetup\ : portsetup.exe + tools\ + data\ + receitas\ + licenses\ (NAO gera zip de release).
#   powershell -NoProfile -ExecutionPolicy Bypass -File empacotar.ps1 [-Out <pasta>] [-XenosRecomp <pasta LP2>] [-ZstdBin <pasta zstd>]
# As ferramentas externas vem de instalacoes que ja existem (nada e baixado):
#   B3 : ferramentas-b3\ (XenosRecomp, dxcompiler.dll, spirv-cross, uam, DLLs llvm-mingw; do instalador da release v0.1.62-installer do B3)
#   LP3: ferramentas-lp3\ (XenosRecomp renut + DLLs, do lp3-nx-installer-v0.3.zip)
# Os dados (shader_common_*.h, shader_layout) ficam em data\ deste projeto.
# -XenosRecomp: pasta com XenosRecomp.exe, dxcompiler.dll, dxil.dll do lp2-nx (receitas\lp2.toml).
# -ZstdBin: pasta com zstd.exe, msys-2.0.dll, msys-zstd-1.dll (zstd do deko3d_shader_package.py do LP2).
param([string]$Out = "$PSScriptRoot\dist\portsetup", [string]$XenosRecomp, [string]$ZstdBin)
$ErrorActionPreference = 'Stop'
if (-not $XenosRecomp) { throw "-XenosRecomp is required: pasta com XenosRecomp.exe, dxcompiler.dll, dxil.dll do lp2-nx" }
if (-not $ZstdBin) { throw "-ZstdBin is required: pasta com zstd.exe, msys-2.0.dll, msys-zstd-1.dll" }
$b3 = "$PSScriptRoot\ferramentas-b3"   # do B3deko-Installer.exe da release v0.1.62-installer (a pasta stage do B3 foi limpa)
$lp3 = "$PSScriptRoot\ferramentas-lp3"   # do lp3-nx-installer-v0.3.zip (release v0.3 do LP3-nx; o build pc-renut do LP3 foi limpo)
$lp2 = $XenosRecomp
$msys = $ZstdBin   # zstd 1.5.7 = o do deko3d_shader_package.py (LP2)
$exe = "$PSScriptRoot\bin\portsetup.exe"
if (-not (Test-Path $exe)) { throw "bin\portsetup.exe missing: run build.ps1 first" }
# confere as fontes ANTES de apagar o dist antigo (em 19/12 um throw depois do Remove-Item deixou o dist sem tools)
foreach ($f in 'XenosRecomp.exe', 'dxcompiler.dll', 'spirv-cross.exe', 'uam.exe', 'libc++.dll', 'libunwind.dll', 'libwinpthread-1.dll') {
    if (-not (Test-Path "$b3\$f")) { throw "missing $b3\$f (dist left as it was)" }
}
foreach ($f in 'zstd.exe', 'msys-2.0.dll', 'msys-zstd-1.dll') { if (-not (Test-Path "$msys\$f")) { throw "missing $msys\$f (dist left as it was)" } }
if (Test-Path $Out) { Remove-Item -Recurse -Force $Out }
New-Item -ItemType Directory -Force "$Out\tools\renut", "$Out\tools\lp2", "$Out\tools\zstd", "$Out\data", "$Out\receitas", "$Out\licenses" | Out-Null
Copy-Item $exe $Out
foreach ($f in 'XenosRecomp.exe', 'dxcompiler.dll', 'spirv-cross.exe', 'uam.exe', 'libc++.dll', 'libunwind.dll', 'libwinpthread-1.dll') {
    if (-not (Test-Path "$b3\$f")) { throw "missing $b3\$f" }
    Copy-Item "$b3\$f" "$Out\tools\"
}
foreach ($f in 'XenosRecomp.exe', 'dxcompiler.dll', 'dxil.dll') {
    if (Test-Path "$lp3\$f") { Copy-Item "$lp3\$f" "$Out\tools\renut\" } else { Write-Warning "LP3 tool not found: $lp3\$f (receitas\lp3.toml will not run)" }
}
foreach ($f in 'XenosRecomp.exe', 'dxcompiler.dll', 'dxil.dll') {
    if (Test-Path "$lp2\$f") { Copy-Item "$lp2\$f" "$Out\tools\lp2\" } else { Write-Warning "LP2 tool not found: $lp2\$f (receitas\lp2.toml will not run)" }
}
foreach ($f in 'zstd.exe', 'msys-2.0.dll', 'msys-zstd-1.dll') { Copy-Item "$msys\$f" "$Out\tools\zstd\" }
Copy-Item "$PSScriptRoot\data\*" "$Out\data\" -Recurse
Copy-Item "$PSScriptRoot\receitas\*.toml" "$Out\receitas\"
Copy-Item "$PSScriptRoot\src\LICENSE" "$Out\licenses\portsetup-GPL-3.0.txt"
Copy-Item "$PSScriptRoot\src\third_party\xxhash\LICENSE" "$Out\licenses\xxhash-BSD-2-Clause.txt"
Copy-Item "$PSScriptRoot\src\third_party\zstd\LICENSE" "$Out\licenses\zstd-BSD.txt"
Copy-Item "$PSScriptRoot\src\third_party\libmspack\COPYING.LIB" "$Out\licenses\libmspack-LGPL-2.1.txt"
Copy-Item "$PSScriptRoot\README.md" "$Out\LEIA-ME-portsetup.md" -ErrorAction SilentlyContinue
$n = (Get-ChildItem $Out -Recurse -File | Measure-Object).Count
$mb = [Math]::Round(((Get-ChildItem $Out -Recurse -File | Measure-Object Length -Sum).Sum / 1MB), 1)
Write-Output "OK: $Out ($n files, $mb MB). The tools come from the existing B3/LP3 installs; see README (third-party licenses)."
