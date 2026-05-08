#!/bin/bash
valgrind --leak-check=full --show-leak-kinds=all --track-origins=yes ./build/iot-gateway configs/gateway.ini
