#!/usr/bin/env bash
# 컴파일 도구 설치 (리눅스 / 맥의 Docker 안 / 리눅스 서버)
# arduino-cli + ESP32 코어 3.3.13 + U8g2 + HuskyLens + DoroPet 라이브러리
# 모든 파일을 GitHub에서 받습니다.
set -euo pipefail

CORE_VER=3.3.13
CLI_VER=1.1.1
HERE="$(cd "$(dirname "$0")/.." && pwd)"
BIN="${BIN_DIR:-/usr/local/bin}"
A="${HOME}/.arduino15"
LIBS="${HOME}/Arduino/libraries"
TMP="$(mktemp -d)"
trap 'rm -rf "$TMP"' EXIT

case "$(uname -m)" in
  x86_64|amd64) CLI_ARCH=64bit; HOST=x86_64 ;;
  aarch64|arm64) CLI_ARCH=ARM64; HOST=aarch64 ;;
  *) echo "지원하지 않는 CPU: $(uname -m)"; exit 1 ;;
esac

echo "[1/6] arduino-cli ${CLI_VER}"
mkdir -p "$BIN"
curl -fsSL "https://github.com/arduino/arduino-cli/releases/download/v${CLI_VER}/arduino-cli_${CLI_VER}_Linux_${CLI_ARCH}.tar.gz" | tar xz -C "$BIN" arduino-cli

echo "[2/6] ESP32 패키지 목록"
mkdir -p "$A"
curl -fsSL -o "$A/package_esp32_index.json" https://raw.githubusercontent.com/espressif/arduino-esp32/gh-pages/package_esp32_index.json

echo "[3/6] ESP32 코어와 컴파일러 내려받기"
python3 - "$A/package_esp32_index.json" "$CORE_VER" "$HOST" > "$TMP/urls.txt" <<'PY'
import json, sys
idx, ver, host = sys.argv[1], sys.argv[2], sys.argv[3]
p = json.load(open(idx))["packages"][0]
plat = next(x for x in p["platforms"] if x["version"] == ver)
print("core", ver, plat["url"])
need = {"esp-x32", "esptool_py", "esp32-libs"}
for d in plat["toolsDependencies"]:
    if d["name"] not in need:
        continue
    t = next(t for t in p["tools"] if t["name"] == d["name"] and t["version"] == d["version"])
    s = next(s for s in t["systems"] if s["host"].startswith(host) and "linux" in s["host"])
    print(d["name"], d["version"], s["url"])
PY
P="$A/packages/esp32"
while read -r name ver url; do
  echo "  - $name $ver"
  f="$TMP/$(basename "$url")"
  curl -fsSL -o "$f" "$url"
  x="$TMP/x_$name"; mkdir -p "$x"
  case "$f" in *.zip) unzip -q "$f" -d "$x" ;; *) tar xf "$f" -C "$x" ;; esac
  # 압축 안에 폴더가 하나뿐이면 그 안의 내용을 씁니다
  src="$x"; [ "$(ls -A "$x" | wc -l)" = 1 ] && [ -d "$x/$(ls -A "$x")" ] && src="$x/$(ls -A "$x")"
  if [ "$name" = core ]; then dest="$P/hardware/esp32/$ver"; else dest="$P/tools/$name/$ver"; fi
  rm -rf "$dest"; mkdir -p "$(dirname "$dest")"; mv "$src" "$dest"
done < "$TMP/urls.txt"

echo "[4/6] 오프라인용 기본 목록 (아두이노 기본 도구는 컴파일에 쓰지 않음)"
python3 - "$A" <<'PY'
import json, os, sys
A = sys.argv[1]
def tool(n, v):
    return {"name": n, "version": v, "systems": [{"host": "x86_64-linux-gnu", "url": "https://example.invalid/x.tar.gz", "archiveFileName": "x.tar.gz", "checksum": "SHA-256:" + "0" * 64, "size": "1"}]}
def pk(n, tools):
    return {"name": n, "maintainer": "local", "websiteURL": "", "email": "", "help": {"online": ""}, "platforms": [], "tools": tools}
stubs = [("arduino", "dfu-util", "0.11.0-arduino5"), ("builtin", "serial-discovery", "1.4.1"), ("builtin", "mdns-discovery", "1.0.9"),
         ("builtin", "ctags", "5.8-arduino11"), ("builtin", "serial-monitor", "0.14.1"), ("builtin", "dfu-discovery", "0.1.2")]
idx = {"packages": [pk("arduino", [tool(n, v) for p, n, v in stubs if p == "arduino"]), pk("builtin", [tool(n, v) for p, n, v in stubs if p == "builtin"])]}
json.dump(idx, open(f"{A}/package_index.json", "w"))
json.dump({"libraries": []}, open(f"{A}/library_index.json", "w"))
for p, n, v in stubs:
    d = f"{A}/packages/{p}/tools/{n}/{v}"
    os.makedirs(d, exist_ok=True)
    f = f"{d}/{n}"
    open(f, "w").write("#!/bin/sh\nexit 0\n")
    os.chmod(f, 0o755)
PY
"$BIN/arduino-cli" config init --overwrite >/dev/null
"$BIN/arduino-cli" config set board_manager.additional_urls https://espressif.github.io/arduino-esp32/package_esp32_index.json

echo "[5/6] 라이브러리: U8g2, HuskyLens, ESP32Servo"
mkdir -p "$LIBS"
rm -rf "$LIBS/U8g2" "$LIBS/HUSKYLENS"
git clone -q --depth 1 --branch 2.37.1 https://github.com/olikraus/U8g2_Arduino.git "$LIBS/U8g2" 2>/dev/null \
  || git clone -q --depth 1 https://github.com/olikraus/U8g2_Arduino.git "$LIBS/U8g2"
git clone -q --depth 1 https://github.com/HuskyLens/HUSKYLENSArduino.git "$TMP/hl"
mv "$TMP/hl/HUSKYLENS" "$LIBS/HUSKYLENS"
# 새 컴파일러(GCC 14)에서 나는 HuskyLens 라이브러리 오류 수정
sed -i 's/return &send_buffer;/return send_buffer;/' "$LIBS/HUSKYLENS/HuskyLensProtocolCore.c"
# 6주 서보 예제(진짜 아두이노 코드)용
rm -rf "$LIBS/ESP32Servo"
git clone -q --depth 1 https://github.com/madhephaestus/ESP32Servo.git "$LIBS/ESP32Servo"

echo "[6/6] DoroPet 라이브러리"
rm -rf "$LIBS/DoroPet"
cp -r "$HERE/firmware/DoroPet" "$LIBS/DoroPet"

echo "설치 완료. 확인: arduino-cli compile --fqbn esp32:esp32:esp32:PartitionScheme=huge_app $LIBS/DoroPet/examples/PetBasic"
