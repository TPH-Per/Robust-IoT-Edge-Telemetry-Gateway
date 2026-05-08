#!/bin/bash

echo "Starting mosquitto..."
sudo systemctl start mosquitto

echo "Starting gateway..."
./build/iot-gateway configs/gateway.ini &
GATEWAY_PID=$!

sleep 10
echo "Simulating network outage (stopping mosquitto)..."
sudo systemctl stop mosquitto

sleep 20
echo "Verifying spool growth..."
# In a real test, we'd check logs or metrics endpoint

echo "Restoring network (starting mosquitto)..."
sudo systemctl start mosquitto

sleep 20
echo "Shutting down..."
kill $GATEWAY_PID
