# Run after build.bat from a fresh PowerShell process.
$ErrorActionPreference = 'Stop'
Set-Location (Split-Path $PSScriptRoot -Parent)
New-Item -ItemType Directory -Force build\qa | Out-Null
$env:TEMP = (Resolve-Path build\qa).Path
$env:TMP = $env:TEMP
$env:Path = "$PWD\build\toolchain\bin;$env:Path"
if (!(Test-Path build\snipz.res)) { throw 'Build with build.bat first' }
gcc -O2 -Isrc -Wall -Wextra -Werror -Wno-missing-field-initializers -Wno-unused-parameter -Wno-sign-compare -ffunction-sections -fdata-sections '-Wl,--gc-sections' qa/update-test.c src/sha256.c src/util.c src/ipc.c src/lang.c -o build/qa/update-test.exe -luser32 -lgdi32
if ($LASTEXITCODE) { throw 'Update test compile failed' }
& .\build\qa\update-test.exe
if ($LASTEXITCODE) { throw 'Update regression' }

gcc -O2 -Isrc -Wall -Wextra -Werror -Wno-sign-compare -ffunction-sections -fdata-sections '-Wl,--gc-sections' src/privacy.c src/draw.S qa/privacy-test.c -o build/qa/privacy-test.exe
if ($LASTEXITCODE) { throw 'Privacy test compile failed' }
& .\build\qa\privacy-test.exe
if ($LASTEXITCODE) { throw "Privacy regression $LASTEXITCODE" }

# Redirect local assembly calls which the linker cannot wrap.
$show = [IO.File]::ReadAllText("$PWD\src\ov_show.S")
$start = $show.IndexOf('FUNC finish')
$end = $show.IndexOf('ENDF', $start)
$body = $show.Substring($start, $end-$start)
$mock = $body.Replace('API MessageBoxW','call qa_message').Replace('call ov_cancel','call qa_cancel').Replace('call show_overlay','call qa_show')
if (!$mock.Contains('call qa_message') -or !$mock.Contains('call qa_show') -or !$mock.Contains('call qa_cancel')) { throw 'Update finish test hooks' }
$utf8 = New-Object System.Text.UTF8Encoding($false)
[IO.File]::WriteAllText("$PWD\build\qa\qa_show.S", $show.Replace($body,$mock), $utf8)

# Observe OCR submissions without opening the interactive helper.
$ocr = [IO.File]::ReadAllText("$PWD\src\ocr_ui.c")
$hook = '    if(op==OP_PANEL){sent_count++;return true;} if(op==OP_HIDE){hidden_count++;return true;} Wire wire = {op,'
$ocr = $ocr.Replace('static bool job_send(', 'int sent_count,hidden_count; static bool job_send(').Replace('    Wire wire = {op,', $hook)
if (!$ocr.Contains('sent_count++')) { throw 'Update OCR test hook' }
[IO.File]::WriteAllText("$PWD\build\qa\qa_ocr.c", $ocr, $utf8)
# Exercise the real keyboard dispatcher without starting the tray or taking system hotkeys.
$main = [IO.File]::ReadAllText("$PWD\src\main.c")
$main += "`nvoid qa_set_config(const Config *cfg) { D.cfg = *cfg; }`n"
[IO.File]::WriteAllText("$PWD\build\qa\qa_main.c", $main, $utf8)
cmd.exe /d /c qa\link.bat
if ($LASTEXITCODE) { throw 'Overlay test compile failed' }
$p = Start-Process -FilePath "$PWD\build\qa\interaction-test.exe" -WorkingDirectory $PWD.Path -PassThru -WindowStyle Hidden
if (!$p.WaitForExit(30000)) { Stop-Process -Id $p.Id; throw 'Overlay test timed out' }
if ($p.ExitCode -ne 0) { throw "Overlay regression $($p.ExitCode), see qa/overlay-test.c and qa/qa_scroll.c" }
'PASS: independent spotlight styles and output, editing, recovery, OCR shortcuts and submission, shortcut conflicts, recording feedback, update dialogs, settings, DPI, toolbar layout and hit tests'
