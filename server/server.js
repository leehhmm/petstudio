// 펫 공작소 서버: 아두이노 코드 컴파일 (arduino-cli) + 웹페이지 제공
// 웹페이지는 GitHub Pages에서 열고, 이 서버는 수업 컴퓨터에서 켜 두면 페이지가 자동으로 찾아 연결해요.
// 실행: node server.js   (PORT 환경변수, 기본 8080)
const http = require('http');
const fs = require('fs');
const fsp = fs.promises;
const path = require('path');
const os = require('os');
const { spawn } = require('child_process');

const PORT = +process.env.PORT || 8080;
const CLI = process.env.ARDUINO_CLI || 'arduino-cli';
const FQBN = process.env.FQBN || 'esp32:esp32:esp32:PartitionScheme=huge_app';
const PUBLIC = path.join(__dirname, 'public');
const BAND_SRC = process.env.BAND_SRC || path.join(__dirname, '..', 'firmware', 'DoroPet', 'examples', 'TrainerBand', 'TrainerBand.ino');
const MAX_CODE = 64 * 1024;
const MAX_BODY = 512 * 1024; // 그린 표정까지 함께 받을 수 있게
// 펫 라이브러리: 이 저장소의 firmware/DoroPet을 바로 써요 (문서 폴더에 복사해 둔 예전 버전보다 먼저)
const PET_LIB = process.env.PET_LIB || path.join(__dirname, '..', 'firmware', 'DoroPet');
const TIMEOUT_MS = (+process.env.COMPILE_TIMEOUT_S || 900) * 1000; // 윈도우 첫 빌드는 5~10분 걸릴 수 있어요
const MAX_QUEUE = 30;
// 다른 주소(예: GitHub Pages의 펫 공작소)에서 이 서버로 컴파일을 요청할 수 있게 허용합니다.
// 특정 주소만 허용하려면 ALLOW_ORIGINS="https://아이디.github.io" 처럼 쉼표로 적어요. 기본은 모두 허용.
const ALLOW_ORIGINS = (process.env.ALLOW_ORIGINS || '*').split(',').map((s) => s.trim()).filter(Boolean);

const MIME = { '.html': 'text/html; charset=utf-8', '.js': 'text/javascript; charset=utf-8', '.css': 'text/css; charset=utf-8', '.svg': 'image/svg+xml', '.png': 'image/png', '.json': 'application/json', '.ico': 'image/x-icon' };

// ---------- 컴파일 큐: 한 번에 하나씩 ----------
let busy = false;
const queue = [];
function enqueue(job) {
  return new Promise((resolve, reject) => {
    if (queue.length >= MAX_QUEUE) return reject(new Error('대기 중인 컴파일이 너무 많아요. 잠시 후 다시 시도해 주세요.'));
    queue.push({ job, resolve, reject });
    pump();
  });
}
async function pump() {
  if (busy || !queue.length) return;
  busy = true;
  const { job, resolve, reject } = queue.shift();
  try { resolve(await job()); } catch (e) { reject(e); } finally { busy = false; pump(); }
}

function run(cmd, args, timeout) {
  return new Promise((resolve) => {
    const p = spawn(cmd, args, { env: process.env });
    let out = '';
    const t = setTimeout(() => { p.kill('SIGKILL'); out += '\n[시간 초과]'; }, timeout);
    p.stdout.on('data', (d) => (out += d));
    p.stderr.on('data', (d) => (out += d));
    p.on('error', (e) => { clearTimeout(t); resolve({ code: -1, out: out + String(e) }); });
    p.on('close', (code) => { clearTimeout(t); resolve({ code, out }); });
  });
}

// ---------- 학생 코드 준비 ----------
function prepare(code) {
  let offset = 0;
  // 펫(Pet)이나 밴드(band)를 쓰는 코드에만 라이브러리를 붙여요. 부품 테스트 같은 일반 아두이노 코드는 그대로 컴파일해요
  const usesPet = /\bPet\s+\w+\s*\(/.test(code.replace(/\/\/[^\n]*/g, '').replace(/\/\*[\s\S]*?\*\//g, '')) || /\bband\s*\./.test(code) || /\bPetFaceReg\b/.test(code);
  if (usesPet && !/#include\s*[<"]DoroPet\.h[>"]/.test(code)) { code = '#include <DoroPet.h>\n' + code; offset = 1; }
  if (!/\bvoid\s+setup\s*\(\s*\)/.test(code)) code += '\nvoid setup() {}\n';
  if (!/\bvoid\s+loop\s*\(\s*\)/.test(code)) code += '\nvoid loop() {}\n';
  return { code, offset };
}

// 컴파일 에러를 아이들이 읽을 수 있는 말로
// '표정 만들기'에서 그린 표정을 C 배열로 붙여요 (스케치 맨 끝에 붙여서 줄 번호는 그대로)
// - 코드의 Pet 동물 종류와 맞는 그림(또는 모든 동물 공통 그림)만
// - 기본 표정 이름(happy 등)으로 그린 그림은 항상, 다른 이름은 코드에서 "이름"으로 쓴 것만
const BUILTIN_FACES = ['normal', 'happy', 'sad', 'surprised', 'sleepy', 'love', 'angry'];
const SPECIES = ['PENGUIN', 'MONKEY', 'LION'];
const FACE_NAME = /^[a-z0-9_가-힣]{1,16}$/;
// 주석을 빈칸으로 (주석 속 'Pet pet(LION...)'을 진짜 선언으로 착각하지 않게)
const noCmt = (c) => c.replace(/\/\*[\s\S]*?\*\//g, (m) => m.replace(/[^\n]/g, ' ')).replace(/\/\/[^\n]*/g, (m) => ' '.repeat(m.length));
function facesCode(code, faces) {
  code = noCmt(code);
  if (!Array.isArray(faces) || !/\bPet\s+\w+\s*\(/.test(code)) return '';
  const m = code.match(/\bPet\s+\w+\s*\(\s*(PENGUIN|MONKEY|LION)/);
  const species = m ? m[1] : 'LION';
  const used = [];
  for (const f of faces.slice(0, 200)) {
    if (!f || typeof f.name !== 'string' || typeof f.bits !== 'string') continue;
    const sp = SPECIES.includes(f.species) ? f.species : '';
    if (!FACE_NAME.test(f.name) || (sp && sp !== species)) continue;
    if (!BUILTIN_FACES.includes(f.name) && !code.includes(`"${f.name}"`)) continue;
    if (used.some((u) => u.name === f.name && u.sp === sp)) continue;
    const bits = Buffer.from(f.bits, 'base64');
    if (bits.length !== 1024) continue;
    used.push({ name: f.name, sp, bits });
  }
  // 이 동물 전용 그림을 먼저 넣어요 (라이브러리 최대 40개)
  used.sort((a, b) => (b.sp ? 1 : 0) - (a.sp ? 1 : 0));
  const list = used.slice(0, 40);
  if (!list.length) return '';
  return '\n// ---- 펫 공작소에서 그린 표정 (자동으로 붙임) ----\n' + list.map((f, i) =>
    `static const uint8_t PETFACE_${i}[1024] = {${Array.from(f.bits).join(',')}};\nstatic PetFaceReg _petface_${i}("${f.name}", PETFACE_${i}${f.sp ? ', ' + f.sp : ''});`).join('\n') + '\n';
}

function hint(msg) {
  let m;
  if ((m = msg.match(/'([^']+)' was not declared in this scope/))) return `'${m[1]}'을(를) 찾을 수 없어요. 철자가 맞는지, 먼저 만들었는지 확인해요.`;
  if (/expected .*';' before/.test(msg)) return '세미콜론(;)이 빠졌어요. 바로 앞 줄 끝을 확인해요.';
  if ((m = msg.match(/expected '([,)}\]])' before/))) return `'${m[1]}'가 빠졌어요.`;
  if (/expected '\}' at end of input/.test(msg)) return "닫는 중괄호 '}'가 빠졌어요.";
  if (/expected unqualified-id/.test(msg)) return '함수 밖에 있으면 안 되는 코드가 있어요. 괄호 짝을 확인해요.';
  if ((m = msg.match(/'class (Pet|Band)' has no member named '([^']+)'/))) return `${m[1] === 'Pet' ? 'pet' : 'band'}.${m[2]}() 함수는 없어요. 함수 도움말을 확인해요.`;
  if (/no matching function for call/.test(msg)) return '함수에 넣은 값의 개수나 종류가 맞지 않아요.';
  if (/invalid conversion from 'const char\*'/.test(msg) || /cannot convert/.test(msg)) return '숫자 자리에 글자(따옴표)를 넣었거나, 그 반대예요.';
  if (/missing terminating " character/.test(msg)) return '따옴표 " 짝이 맞지 않아요.';
  if (/redefinition of/.test(msg)) return '같은 이름을 두 번 만들었어요.';
  return '';
}
function parseErrors(out, offset, sketchName) {
  const errs = [];
  const re = new RegExp(`${sketchName}\\.ino:(\\d+):(\\d+):\\s*(error|warning):\\s*(.*)`, 'g');
  let m;
  while ((m = re.exec(out))) {
    if (m[3] !== 'error') continue;
    const line = Math.max(1, +m[1] - offset);
    if (errs.some((e) => e.line === line && e.msg === m[4])) continue;
    errs.push({ line, col: +m[2], msg: m[4], hint: hint(m[4]) });
  }
  return errs.slice(0, 20);
}

// 빌드 폴더를 이름별로 고정해 라이브러리 컴파일 결과를 재사용합니다 (큐가 한 번에 하나씩 실행하므로 안전)
const WORK = process.env.WORK_DIR || path.join(os.tmpdir(), 'petstudio-build');
function trimFF(buf) {
  let end = buf.length;
  while (end > 0 && buf[end - 1] === 0xff) end--;
  end = Math.min(buf.length, Math.ceil(end / 4096) * 4096);
  return buf.subarray(0, end);
}
async function compile(source, { offset = 0, name = 'sketch' } = {}) {
  const base = path.join(WORK, name);
  const sk = path.join(base, name);
  const outDir = path.join(base, 'out');
  const buildDir = path.join(base, 'build');
  await fsp.mkdir(sk, { recursive: true });
  await fsp.rm(outDir, { recursive: true, force: true });
  await fsp.writeFile(path.join(sk, name + '.ino'), source);
  const t0 = Date.now();
  const libArgs = fs.existsSync(path.join(PET_LIB, 'library.properties')) ? ['--library', PET_LIB] : [];
  const r = await run(CLI, ['compile', '--fqbn', FQBN, '--build-path', buildDir, '--output-dir', outDir, '--no-color', ...libArgs, sk], TIMEOUT_MS);
  const ms = Date.now() - t0;
  const clean = r.out.split(base).join('');
  if (r.code !== 0) return { ok: false, ms, errors: parseErrors(r.out, offset, name), log: clean.slice(-6000) };
  const bin = trimFF(await fsp.readFile(path.join(outDir, name + '.ino.merged.bin')));
  const size = (clean.match(/Sketch uses (\d+) bytes \((\d+)%\)/) || []).slice(1);
  return { ok: true, ms, size: size.length ? { bytes: +size[0], percent: +size[1] } : null, bin: bin.toString('base64'), log: clean.slice(-3000) };
}

// ---------- HTTP ----------
function send(res, status, body, type = 'application/json; charset=utf-8') {
  res.writeHead(status, { 'Content-Type': type, 'Cache-Control': 'no-store' });
  res.end(typeof body === 'string' || Buffer.isBuffer(body) ? body : JSON.stringify(body));
}
function readBody(req) {
  return new Promise((resolve, reject) => {
    let size = 0; const chunks = [];
    req.on('data', (c) => { size += c.length; if (size > MAX_BODY) { reject(new Error('코드가 너무 길어요.')); req.destroy(); } else chunks.push(c); });
    req.on('end', () => resolve(Buffer.concat(chunks).toString('utf8')));
    req.on('error', reject);
  });
}

function cors(req, res) {
  const origin = req.headers.origin;
  if (!origin) return;
  const ok = ALLOW_ORIGINS.includes('*') || ALLOW_ORIGINS.includes(origin);
  if (!ok) return;
  res.setHeader('Access-Control-Allow-Origin', ALLOW_ORIGINS.includes('*') ? '*' : origin);
  res.setHeader('Vary', 'Origin');
  res.setHeader('Access-Control-Allow-Methods', 'GET, POST, OPTIONS');
  res.setHeader('Access-Control-Allow-Headers', 'Content-Type');
  // 크롬: 인터넷 주소의 페이지가 내 컴퓨터(localhost)에 요청할 때 필요한 허락
  res.setHeader('Access-Control-Allow-Private-Network', 'true');
  res.setHeader('Access-Control-Max-Age', '600');
}

const server = http.createServer(async (req, res) => {
  const url = new URL(req.url, 'http://x');
  cors(req, res);
  if (req.method === 'OPTIONS') { res.writeHead(204); return res.end(); }
  try {
    if (req.method === 'GET' && url.pathname === '/api/health') {
      const v = await run(CLI, ['version'], 10000);
      return send(res, 200, { ok: v.code === 0, cli: v.out.trim(), fqbn: FQBN, queue: queue.length, busy });
    }
    if (req.method === 'POST' && url.pathname === '/api/compile') {
      const { code, faces } = JSON.parse((await readBody(req)) || '{}');
      if (typeof code !== 'string' || !code.trim()) return send(res, 400, { ok: false, error: '코드가 비어 있어요.' });
      if (code.length > MAX_CODE) return send(res, 400, { ok: false, error: '코드가 너무 길어요.' });
      const p = prepare(code);
      const fc = facesCode(code, faces);
      const result = await enqueue(() => compile(p.code + fc, { offset: p.offset }));
      return send(res, 200, result);
    }
    if (req.method === 'POST' && url.pathname === '/api/band') {
      const kit = Math.max(1, Math.min(99, parseInt(url.searchParams.get('kit'), 10) || 1));
      let src = await fsp.readFile(BAND_SRC, 'utf8');
      src = src.replace(/#define KIT_ID \d+/, `#define KIT_ID ${kit}`);
      const result = await enqueue(() => compile(src, { name: 'TrainerBand' }));
      return send(res, 200, { ...result, kit });
    }
    if (req.method === 'GET') {
      let p = decodeURIComponent(url.pathname);
      if (p.endsWith('/')) p += 'index.html';
      const file = path.normalize(path.join(PUBLIC, p));
      if (!file.startsWith(PUBLIC)) return send(res, 403, 'forbidden', 'text/plain');
      const data = await fsp.readFile(file).catch(() => null);
      if (!data) return send(res, 404, 'not found', 'text/plain');
      return send(res, 200, data, MIME[path.extname(file)] || 'application/octet-stream');
    }
    send(res, 404, { ok: false, error: 'not found' });
  } catch (e) {
    send(res, 500, { ok: false, error: e.message || String(e) });
  }
});

server.listen(PORT, '0.0.0.0', () => {
  console.log(`펫 공작소 서버 실행 중: http://localhost:${PORT}`);
  console.log(`컴파일 보드: ${FQBN}`);
  // 6주 서보 예제(진짜 아두이노 코드)에 쓰는 ESP32Servo 라이브러리가 없으면 한 번 설치해요
  run(CLI, ['lib', 'list'], 60000).then((r) => {
    if (/ESP32Servo/.test(r.out)) return;
    console.log('ESP32Servo 라이브러리 설치 중...');
    return run(CLI, ['lib', 'install', 'ESP32Servo'], 300000).then((x) => console.log(x.code === 0 ? 'ESP32Servo 설치 완료' : 'ESP32Servo 설치 실패 (인터넷 연결을 확인해 주세요)'));
  }).catch(() => {});
  // 첫 컴파일이 느리지 않도록 미리 한 번 빌드해 둡니다
  if (process.env.WARMUP !== '0') {
    enqueue(() => compile(prepare('Pet pet(LION, REAL);\nvoid loop() { pet.drive(band.pitch(), band.roll()); }\n').code))
      .then((r) => console.log(`준비 빌드 ${r.ok ? '완료' : '실패'} (${(r.ms / 1000).toFixed(0)}초)`))
      .catch(() => {});
  }
});
