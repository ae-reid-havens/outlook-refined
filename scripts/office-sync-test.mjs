// Builds scripts/office-sync-test.cpp with Windhawk's own clang and runs it. Windows only,
// with Windhawk installed; it touches nothing outside a temp folder of its own.
// Usage: node scripts/office-sync-test.mjs   (exit 1 on a failure)
import { execFileSync } from 'node:child_process';
import { mkdtempSync, rmSync } from 'node:fs';
import { tmpdir } from 'node:os';
import { join } from 'node:path';
import { fileURLToPath } from 'node:url';

const windhawk = process.env.WINDHAWK_DIR || 'C:\\Program Files\\Windhawk';
const source = fileURLToPath(new URL('office-sync-test.cpp', import.meta.url));
const out = mkdtempSync(join(tmpdir(), 'olkt-sync-build-'));
const exe = join(out, 'office-sync-test.exe');
try {
  execFileSync(join(windhawk, 'Compiler', 'bin', 'clang++.exe'), [
    '-std=c++23', '-DUNICODE', '-D_UNICODE', '-DWINVER=0x0A00', '-D_WIN32_WINNT=0x0A00',
    '-DWH_MOD', '-DWH_EDITING', '-DOLKT_SYNC_TEST', '-include', 'windhawk_api.h', '-target', 'x86_64-w64-mingw32', '-Wall',
    source, '-o', exe, '-static', '-lole32', '-loleaut32', '-lurlmon', '-lbcrypt',
  ], { cwd: join(windhawk, 'Compiler'), stdio: 'inherit' });
  execFileSync(exe, [], { stdio: 'inherit' });
} catch {
  process.exitCode = 1;
} finally {
  rmSync(out, { recursive: true, force: true });
}
