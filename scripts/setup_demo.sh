#!/bin/bash

# Install dependencies on Ubuntu/Debian
sudo apt-get update
sudo apt-get install -y build-essential cmake libmosquitto-dev libpaho-mqtt-dev libcurl4-openssl-dev libssl-dev valgrind mosquitto mosquitto-clients

# Start mosquitto broker
sudo systemctl start mosquitto

echo "Setup complete. To build the project:"
echo "mkdir build && cd build && cmake .. && make"
