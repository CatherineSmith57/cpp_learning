$todoFile = "$PSScriptRoot\todo.txt"
if (-not (Test-Path $todoFile)) { New-Item -ItemType File -Path $todoFile -Force | Out-Null }

function Show-Help {
    @"
使用方法:
  查看:  .\todo.ps1
  添加:  .\todo.ps1 add "写作业"
  完成:  .\todo.ps1 done 1
  删除:  .\todo.ps1 remove 1
  清空:  .\todo.ps1 clear
"@
}

function Show-Todo {
    Write-Host "`n========== 今日待办 ==========" -ForegroundColor Cyan
    if (-not (Test-Path $todoFile) -or (Get-Content $todoFile).Count -eq 0) {
        Write-Host "没有待办事项" -ForegroundColor Green
    } else {
        $lines = Get-Content $todoFile
        for ($i = 0; $i -lt $lines.Count; $i++) {
            Write-Host "  $($i+1). $($lines[$i])"
        }
    }
    Write-Host "==============================`n"
}

function Add-Todo {
    $item = "[ ] " + ($args -join " ")
    Add-Content -Path $todoFile -Value $item
    Write-Host "✅ 已添加: $item" -ForegroundColor Green
    Show-Todo
}

function Complete-Todo {
    $lines = Get-Content $todoFile
    $num = [int]$args[0]
    if ($num -ge 1 -and $num -le $lines.Count) {
        $lines[$num-1] = $lines[$num-1] -replace "^\[ \]", "[x]"
        Set-Content -Path $todoFile -Value $lines
        Write-Host "✅ 已完成 #$num" -ForegroundColor Green
        Show-Todo
    }
}

switch ($args[0]) {
    "add" { Add-Todo $args[1..$args.Count] }
    "done" { Complete-Todo $args[1] }
    "remove" { $lines = Get-Content $todoFile; $lines = $lines | Where-Object { $_ -ne $lines[[int]$args[1]-1] }; Set-Content $todoFile $lines; Show-Todo }
    "clear" { Clear-Content $todoFile; Write-Host "已清空" }
    default { Show-Todo }
}
