# PoolPlay: the C++ app plus the Node.js web interface, in one image.
#
#   docker build -t poolplay .
#   docker run --rm -p 3000:3000 poolplay
#
# then open http://localhost:3000

# ---- Stage 1: compile the C++ app and install the server's npm packages ----
FROM ubuntu:26.04 AS build

RUN apt-get update && apt-get install -y --no-install-recommends \
        g++ cmake make \
        libboost-program-options-dev libboost-dev \
        libssl-dev nlohmann-json3-dev \
        nodejs npm \
    && rm -rf /var/lib/apt/lists/*

WORKDIR /src
COPY CMakeLists.txt .
COPY src/ src/
# Boost is linked statically, so the final image does not need it
RUN cmake -S . -B build -DCMAKE_BUILD_TYPE=Release -DBoost_USE_STATIC_LIBS=ON -Wno-dev \
    && cmake --build build -j"$(nproc)"

WORKDIR /src/web/server
COPY web/server/package.json web/server/package-lock.json ./
RUN npm ci --omit=dev

# ---- Stage 2: the image that runs; no compilers or build tools ----
FROM ubuntu:26.04

# ca-certificates (it brings in OpenSSL) lets the app fetch from Svenska Spel over HTTPS
RUN apt-get update && apt-get install -y --no-install-recommends \
        nodejs ca-certificates \
    && rm -rf /var/lib/apt/lists/*

# Same layout as the repo: server.js runs ../../build/app, and the app
# reads ../input and writes ../output next to its own folder.
WORKDIR /app
COPY --from=build /src/build/app build/app
COPY --from=build /src/web/server/node_modules web/server/node_modules
COPY web/server/package.json web/server/server.js web/server/
COPY web/client/ web/client/
RUN mkdir -p input output && chown -R ubuntu:ubuntu output

# Run as the image's ordinary (non-root) user
USER ubuntu

ENV NODE_ENV=production
ENV PORT=3000
EXPOSE 3000

WORKDIR /app/web/server
CMD ["node", "server.js"]
