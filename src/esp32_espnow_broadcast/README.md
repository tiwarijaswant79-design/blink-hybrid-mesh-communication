# Three-ESP32 ESP-NOW Broadcast Demo

This is a proposed starter implementation for the BLink three-node local broadcast demonstration.

## Important scope

This sketch demonstrates one-hop ESP-NOW broadcast between ESP32 boards. It is **not** a multi-hop mesh network. It does not include routing, store-and-forward, encryption, sender authentication, reliable delivery, a phone app, a laptop gateway, or emergency-service integration.

## Requirements

- 3 ESP32 development boards
- USB data cables
- Arduino IDE
- Espressif Arduino-ESP32 board package **3.x**
- No external Wi-Fi router required

## Flashing

1. Open `blink_espnow_broadcast.ino` in Arduino IDE.
2. Select the correct ESP32 board and COM port.
3. Set `NODE_ID` to `1`; compile and upload to the first board.
4. Change `NODE_ID` to `2`; upload to the second board.
5. Change `NODE_ID` to `3`; upload to the third board.
6. Keep `WIFI_CHANNEL` identical on all three boards.
7. Open each Serial Monitor at **115200 baud** and set line ending to **Newline**.
8. Type a message in one node's Serial Monitor. Other nodes on the same channel should display it.

## Test procedure

- Power all three nodes.
- Confirm each reports its node ID and MAC address.
- Send a short test message from node 1; check nodes 2 and 3.
- Repeat from nodes 2 and 3.
- Record any missed messages, distance, environment, and board/antenna details.

## Limitations and cautions

- Broadcast is unencrypted in this demo (`encrypt = false`).
- Do not send personal, medical, confidential, or emergency-critical information.
- ESP-NOW send callback success is not proof that every receiving application processed the packet.
- This sketch uses callback signatures for Arduino-ESP32 core 3.x. Older 2.x installations use different callback signatures.
- Packet loss and range depend on hardware, interference, antenna, power, and environment.
- A broadcast received by multiple nodes does not automatically create a mesh or relay network.

## Node configuration

The same sketch is used on all boards. Only `NODE_ID` changes:
- Board A: `#define NODE_ID 1`
- Board B: `#define NODE_ID 2`
- Board C: `#define NODE_ID 3`

