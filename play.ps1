# Starts the game for playing (sound on, fullscreen, controller). Mode: smooth | balanced | detail. -FrameGen: AMD in-between pictures. -Overlay: speed panel (F2).
param([Parameter(Mandatory)][string]$Game, [string]$Engine = "$PSScriptRoot\engine-build", [ValidateSet('smooth', 'balanced', 'detail')][string]$Mode = 'balanced', [switch]$FrameGen, [switch]$Overlay, [ValidateSet(576, 648, 720, 900, 1080)][int]$Render = 720, [switch]$FullEmbers, [switch]$NoEdgeSmoothing)
$dir = $Engine; $q = "$PSScriptRoot\game-patches"; $logs = "$PSScriptRoot\logs"
if (Get-Process kyty_emulator -ErrorAction SilentlyContinue) { Write-Host 'The game is already running.'; Start-Sleep 4; exit 1 }
$patch = @{ smooth = 'ladder15'; balanced = 'ladder11'; detail = 'ladder8' }[$Mode]
$set = @{
    KYTY_GPL = '1'; KYTY_WAVE32_COMPUTE = '1'; KYTY_PERF_IR_DOM_LOADS = '1'; KYTY_SHADER_PRECOMPILE = '1'; KYTY_SHADER_PRECOMPILE_THREADS = '4'
    KYTY_SHADER_PRECOMPILE_WAIT_SEC = '60'; KYTY_COMPUTE_ASYNC_THREADS = '3'; KYTY_PERF_SHADER_REUSE_MB = '1024'; KYTY_STAGING_BUFFER_MB = '256'
    KYTY_TEXTURE_MIP_CAP = '0'; KYTY_STALL_WATCHDOG_S = '15'; KYTY_TRACE_FRAMETIME = '1'; KYTY_TRACE_SLOW_FRAMES = '70' # frame times in the log, to look up dips afterwards
    # work reaches the graphics card sooner (measured at the village gate: about 17 -> 23 fps together with the half-float fix)
    KYTY_SLICE_COALESCE = '0'; KYTY_SUBMIT_EVERY = '64'; KYTY_PRIORITY_LANE = '1'; KYTY_LANE_LEAD = '150'; KYTY_PAGE_SPLIT = '1'
    # fewer busy threads for a 6-core processor (at 576p: 27.5 -> 29 fps standing, 22.7 -> 24.4 walking)
    KYTY_RESOLVE_HELPERS = '1'; KYTY_GPU_SPIN_US = '200'; KYTY_GPU_THREAD_CPUS = 'off'
}
# six ember and smoke effects loop over every triangle of the burning mesh one by one; stop after 256 (opening cutscene 14 -> 21 fps, Snake fight 14 -> 28, embers start from part of the surface). -FullEmbers turns this off.
if (-not $FullEmbers) { $set.KYTY_SHADER_LOOP_LIMIT_HASHES = 'c249c7687ba0ffba:256,1d1b6de62e16a046:256,75cf672acfbe7444:256,b5783df99a323e43:256,a2188b457ca2bb00:256,3402c3cea968b158:256' }
if ($FrameGen) { $set.KYTY_FSR_FG = '1' }
if (-not $NoEdgeSmoothing) { $set.KYTY_EDGE_SMOOTH = '1' }
foreach ($k in $set.Keys) { Set-Item "env:$k" $set[$k] }
$a = @('--fullscreen', '--present-mode', 'Mailbox', '--shader-cache', '--readback-linear-images', 'true', '--tessellation',
    '--skip-notice-screen', '--amd-cpu', '--no-trophy-notifications', '--vblank-frequency', '120', '--game', "`"$game`"",
    '--game-patch', "`"$q\combined-render$Render-$patch-rtgi-off.json`"")
if ($Overlay) { $a += '--perf-overlay' }
New-Item -ItemType Directory -Force $logs | Out-Null
$log = "$logs\play-{0}" -f (Get-Date -Format 'MMdd-HHmmss')
Write-Host "Starting Ghost of Yotei ($Mode). It is normal that the title shows 'preparing shaders' at first."
Start-Process "$dir\kyty_emulator.exe" -ArgumentList $a -WorkingDirectory $dir -RedirectStandardOutput "$log.out" -RedirectStandardError "$log.err"
