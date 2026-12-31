// Starts a finished program and checks that its three faces work: commands, AI agents, the window.
// node scripts/smoke.mjs PROGRAM [--no-window]
import { spawn, spawnSync } from 'node:child_process'
import { mkdtempSync, readFileSync, rmSync, writeFileSync } from 'node:fs'
import { tmpdir } from 'node:os'
import { join, resolve } from 'node:path'
import assert from 'node:assert/strict'

const program = resolve(process.argv[2])
const run = (...words) => {
  const r = spawnSync(program, words, { encoding: 'utf8', timeout: 60_000 })
  assert.equal(r.status, 0, `${words.join(' ')}: ${r.error ?? r.stderr}`)
  return r.stdout
}

assert.match(run('word-count', 'one two three'), /3 words/)
assert.match(run('help'), /443 everyday tools/)

const folder = mkdtempSync(join(tmpdir(), 'tinkerdrawer-smoke-'))
try {
  const file = join(folder, 'höllo.txt')
  writeFileSync(file, 'hello\n')
  assert.match(run('sha256', file), /5891b5b522d5df086d0ff0b110fbd9d21bb4fc7163af34d08286a2e846f6be03/)
  assert.equal(readFileSync(file, 'utf8'), 'hello\n')
} finally {
  rmSync(folder, { recursive: true })
}
console.log('commands: ok')

const calls = [
  { jsonrpc: '2.0', id: 1, method: 'initialize', params: { protocolVersion: '2025-06-18', capabilities: {}, clientInfo: { name: 'smoke', version: '1' } } },
  { jsonrpc: '2.0', method: 'notifications/initialized' },
  { jsonrpc: '2.0', id: 2, method: 'tools/call', params: { name: 'run_tool', arguments: { tool: 'word-count', settings: { text: 'one two' } } } },
]
const mcp = spawnSync(program, ['mcp'], { input: calls.map((c) => JSON.stringify(c) + '\n').join(''), encoding: 'utf8', timeout: 60_000 })
assert.match(mcp.stdout, /2 words/, mcp.stderr)
console.log('agents: ok')

if (!process.argv.includes('--no-window')) {
  const window = spawn(program, [], { stdio: 'inherit' })
  const ended = await Promise.race([
    new Promise((done) => window.on('exit', (code, signal) => done(code ?? signal))),
    new Promise((done) => setTimeout(done, 8000, 'open')),
  ])
  window.kill()
  assert.equal(ended, 'open', `the window closed by itself: ${ended}`)
  console.log('window: ok')
}
process.exit(0)
