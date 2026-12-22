#!/usr/bin/env python3
"""Receive the "DHT11 + TCP" readings from the trainer kit and print them.

Usage: python3 tools/tcp_logger.py [port]   (default 9000, matches TCP_SERVER_PORT)
"""
import datetime
import socket
import sys

port = int(sys.argv[1]) if len(sys.argv) > 1 else 9000

with socket.create_server(("", port)) as server:
    print(f"Listening on port {port}, Ctrl+C to stop")
    while True:
        conn, addr = server.accept()
        with conn:
            conn.settimeout(5)
            try:
                line = conn.recv(256).decode(errors="replace").strip()
            except socket.timeout:
                continue
            print(f"{datetime.datetime.now():%H:%M:%S}  {addr[0]}  {line}")
