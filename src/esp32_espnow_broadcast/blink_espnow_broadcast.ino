/*
  BLink — three-node ESP32 broadcast demonstrator
  Transport: ESP-NOW broadcast
  Target: Arduino-ESP32 core 3.x

  Flash the SAME sketch to all three ESP32 boards.
  Change NODE_ID below for each board: 1, 2, and 3.

  This is a simple local broadcast demonstration, NOT a complete mesh.
  It does not implement multi-hop routing, store-and-forward, encryption,
  authentication, delivery guarantees, or emergency-service integration.
*/

#include <WiFi.h>
#include <esp_now.h>
#include <esp_wifi.h>

#define NODE_ID 1                  // Set to 1, 2, or 3 on each board
#define WIFI_CHANNEL 1             // Keep identical on all nodes
#define MAX_MESSAGE_LEN 180

static const uint8_t BROADCAST_ADDRESS[6] = {
  0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF
};

typedef struct __attribute__((packed)) {
  uint8_t senderId;
  uint32_t sequence;
  char message[MAX_MESSAGE_LEN];
} BLinkPacket;

uint32_t messageSequence = 0;

void onDataSent(const wifi_tx_info_t *info, esp_now_send_status_t status) {
  Serial.print("[TX] ");
  Serial.println(status == ESP_NOW_SEND_SUCCESS ? "MAC-layer send success" : "send failed");
  // MAC-layer success does not prove that every receiver application processed the message.
}

void onDataReceived(const esp_now_recv_info_t *info, const uint8_t *data, int len) {
  if (len != sizeof(BLinkPacket)) {
    Serial.printf("[RX] Ignored packet with unexpected size: %d bytes\n", len);
    return;
  }

  BLinkPacket packet;
  memcpy(&packet, data, sizeof(packet));

  if (packet.senderId == NODE_ID) {
    return; // Ignore own-origin packets if they are received back.
  }

  packet.message[MAX_MESSAGE_LEN - 1] = '\0';

  Serial.println();
  Serial.println("========== BLINK MESSAGE ==========");
  Serial.printf("From node : %u\n", packet.senderId);
  Serial.printf("Sequence  : %lu\n", (unsigned long)packet.sequence);
  Serial.printf("Message   : %s\n", packet.message);
  Serial.println("===================================");
  Serial.print("> ");
}

bool addBroadcastPeer() {
  esp_now_peer_info_t peerInfo = {};
  memcpy(peerInfo.peer_addr, BROADCAST_ADDRESS, 6);
  peerInfo.channel = WIFI_CHANNEL;
  peerInfo.encrypt = false; // Demo only. Do not use for sensitive messages.
  peerInfo.ifidx = WIFI_IF_STA;

  esp_err_t result = esp_now_add_peer(&peerInfo);
  if (result == ESP_OK || result == ESP_ERR_ESPNOW_EXIST) {
    return true;
  }

  Serial.printf("Failed to add broadcast peer. Error: %d\n", result);
  return false;
}

void sendMessage(const String &text) {
  if (text.length() == 0) return;

  BLinkPacket packet = {};
  packet.senderId = NODE_ID;
  packet.sequence = ++messageSequence;

  String clipped = text.substring(0, MAX_MESSAGE_LEN - 1);
  clipped.toCharArray(packet.message, sizeof(packet.message));

  esp_err_t result = esp_now_send(
    BROADCAST_ADDRESS,
    reinterpret_cast<const uint8_t *>(&packet),
    sizeof(packet)
  );

  if (result == ESP_OK) {
    Serial.printf("[TX] Queued message #%lu: %s\n",
                  (unsigned long)packet.sequence, packet.message);
  } else {
    Serial.printf("[TX] Failed to queue message. Error: %d\n", result);
  }
}

void setup() {
  Serial.begin(115200);
  delay(800);

  Serial.println();
  Serial.println("===================================");
  Serial.println(" BLink — ESP-NOW Broadcast Demo");
  Serial.printf(" Node ID: %u\n", NODE_ID);
  Serial.println("===================================");

  WiFi.mode(WIFI_STA);
  WiFi.disconnect();

  esp_err_t channelResult = esp_wifi_set_channel(
    WIFI_CHANNEL, WIFI_SECOND_CHAN_NONE
  );
  if (channelResult != ESP_OK) {
    Serial.printf("Warning: could not set Wi-Fi channel (%d)\n", channelResult);
  }

  Serial.print("MAC address: ");
  Serial.println(WiFi.macAddress());

  if (esp_now_init() != ESP_OK) {
    Serial.println("ERROR: ESP-NOW initialization failed. Restarting...");
    delay(1500);
    ESP.restart();
  }

  esp_now_register_send_cb(onDataSent);
  esp_now_register_recv_cb(onDataReceived);

  if (!addBroadcastPeer()) {
    Serial.println("ERROR: Could not register broadcast peer.");
    while (true) delay(1000);
  }

  Serial.println("Ready. Type a message and press Enter.");
  Serial.println("> ");
}

void loop() {
  static String input;

  while (Serial.available()) {
    char c = static_cast<char>(Serial.read());

    if (c == '\r') continue;

    if (c == '\n') {
      input.trim();
      sendMessage(input);
      input = "";
      Serial.print("> ");
    } else if (input.length() < MAX_MESSAGE_LEN - 1) {
      input += c;
    }
  }

  delay(5);
}
