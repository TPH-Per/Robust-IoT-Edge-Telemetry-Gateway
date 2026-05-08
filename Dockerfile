FROM ubuntu:22.04

RUN apt-get update && apt-get install -y \
    build-essential \
    cmake \
    libmosquitto-dev \
    libpaho-mqtt-dev \
    libcurl4-openssl-dev \
    libssl-dev \
    valgrind \
    git \
    && rm -rf /var/lib/apt/lists/*

WORKDIR /app

COPY . .

RUN mkdir build && cd build && cmake .. && make
