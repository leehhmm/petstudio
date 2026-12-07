# 펫 공작소 서버 (웹페이지 + ESP32 컴파일)
FROM node:22-bookworm-slim
RUN apt-get update && apt-get install -y --no-install-recommends curl ca-certificates git python3 unzip \
 && rm -rf /var/lib/apt/lists/*
WORKDIR /app
COPY firmware ./firmware
COPY scripts ./scripts
RUN bash scripts/install-toolchain.sh
# 코어와 라이브러리를 미리 한 번 빌드해 첫 컴파일을 빠르게
RUN arduino-cli compile --fqbn esp32:esp32:esp32:PartitionScheme=huge_app ~/Arduino/libraries/DoroPet/examples/PetBasic > /dev/null
COPY server ./server
ENV PORT=8080 NODE_ENV=production
EXPOSE 8080
CMD ["node", "server/server.js"]
