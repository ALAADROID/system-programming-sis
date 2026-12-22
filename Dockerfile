# syntax=docker/dockerfile:1.4

FROM ubuntu:22.04

ENV DEBIAN_FRONTEND=noninteractive

WORKDIR /app

RUN --mount=type=secret,id=host-ca,target=/tmp/host-ca.crt,mode=0444 \
    sed -i 's|http://|https://|g' /etc/apt/sources.list && \
    apt-get update -o Acquire::https::CAInfo=/tmp/host-ca.crt && \
    apt-get install -y --no-install-recommends \
    -o Acquire::https::CAInfo=/tmp/host-ca.crt \
    ca-certificates g++ make cmake pkg-config libpqxx-dev && \
    rm -rf /var/lib/apt/lists/*

COPY CMakeLists.txt .
COPY include/ include/
COPY src/ src/
COPY tests/ tests/

RUN cmake -S . -B build && cmake --build build

CMD ["./build/sis-app"]
