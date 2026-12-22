# BLink — BharatLink
### Hybrid Mesh Communication Infrastructure (HSCI)

**A resilient communication concept for situations where conventional connectivity is weak, unavailable, or disrupted.**

BLink explores how nearby devices can exchange and relay essential messages across a hybrid network, combining local device-to-device communication with optional internet-connected bridge nodes.

> **Project status:** Prototype / ongoing development. The current demonstration described by the team uses three ESP32 boards to demonstrate local message broadcasting. The broader phone-to-phone mesh, store-and-forward, secure messaging, emergency workflows, and gateway functions are architectural goals and should be treated as planned or in-progress until implemented and tested.

---

## At a glance

| Field | Details |
|---|---|
| Project | BLink (BharatLink) |
| Full concept | Hybrid Mesh Communication Infrastructure (HSCI) |
| Project lead | Jaswant Prakash Tiwari |
| Collaborator | Ashutosh Rath |
| Academic affiliation | B.Tech Computer Science & Engineering, Dr. C. V. Raman University, Chhattisgarh |
| Presentation context | Odiapreneur 3.0; project presentation at IIT Bhubaneswar |
| Current demonstrator | Three-ESP32 local broadcast demonstration |
| Focus areas | Offline communication, mesh networking, emergency communication, IoT |

## The problem

Communication systems often depend on cellular coverage, internet access, or centralized infrastructure. During network outages, in remote areas, or in emergency situations, people may struggle to share short, time-sensitive messages.

BLink investigates a complementary approach: let nearby devices communicate locally and, where available, pass messages through other participating devices or a connected gateway.

BLink is intended as a research and prototyping effort. It is not a replacement for emergency services or a guaranteed emergency communications system.

## The proposed approach

BLink is designed around a hybrid communication model:

1. **Local communication:** nearby participating devices exchange messages without requiring every device to have internet access.
2. **Relay concept:** participating nodes can help pass messages beyond the direct radio range of the originating device.
3. **Store-and-forward concept:** a node may retain a message and forward it when a suitable connection becomes available.
4. **Gateway concept:** an internet-connected laptop or other gateway may bridge local traffic to an online service.
5. **Emergency-oriented workflows:** the longer-term concept includes SOS and alert workflows, including potential ambulance coordination and public-safety alerts.

The exact radio technology, message format, routing behavior, encryption design, and gateway protocol must be documented against the implementation as they are completed. Do not assume every proposed capability is already available in the current demo.

## Current prototype

The current physical demonstration is based on **three ESP32 boards** and is intended to show local message broadcasting between microcontroller nodes.

The demonstration is a starting point for validating device discovery and message exchange. It does not, by itself, prove a complete multi-hop mesh network, end-to-end encryption, reliable store-and-forward delivery, or integration with emergency-service infrastructure.

### Prototype evidence to add

Add your own photographs, wiring diagrams, serial-monitor screenshots, and a short demo video to the `assets/` folder. Only include images and results captured from the actual build.

Suggested filenames:
- `assets/prototype-overview.jpg`
- `assets/esp32-node-setup.jpg`
- `assets/serial-monitor-demo.png`
- `assets/system-architecture.png`

## System architecture

See [`docs/ARCHITECTURE.md`](docs/ARCHITECTURE.md) for the concept architecture and implementation boundaries.

At a high level:

```text
[Phone / Local Device]  <---- local link ---->  [Nearby BLink Node]
                                                   |
                                             relay / forwarding
                                                   |
                                             [BLink Node]
                                                   |
                                          [Optional Gateway]
                                                   |
                                                Internet
```

This is a conceptual view, not a claim that every connection shown is implemented in the current prototype.

## Planned capabilities

- Local device-to-device messaging
- Multi-node message relaying
- Store-and-forward delivery when nodes reconnect
- Optional online gateway / bridge
- Message integrity and end-to-end security
- Emergency SOS message workflow
- Role-based alerting for designated responders
- Delivery status and basic network diagnostics

See [`docs/ROADMAP.md`](docs/ROADMAP.md) for a staged development plan.

## Technology

**Confirmed in the current demonstrator**
- ESP32 development boards
- Embedded firmware for local message broadcasting

**Potential / planned components**
- Smartphone client
- Laptop-based gateway or administration node
- Bluetooth Low Energy (BLE) or another suitable local radio transport
- Secure message envelope, identity, and key-management design
- Backend / internet bridge, if required

Update this section with exact board variants, framework versions, libraries, pin mappings, and tested transport protocols before publishing implementation code.

## Repository structure

```text
BLink_GitHub_Repository/
├── README.md
├── .gitignore
├── CONTRIBUTING.md
├── SECURITY.md
├── LICENSE-NOTICE.md
├── GITHUB_UPLOAD_GUIDE.txt
├── docs/
│   ├── ARCHITECTURE.md
│   ├── DEMO_AND_VALIDATION.md
│   ├── ROADMAP.md
│   └── PRESENTATION.md
├── hardware/
│   └── README.md
├── src/
│   └── README.md
└── assets/
    └── README.md
```

## About the project lead

**Jaswant Prakash Tiwari** is a first-year B.Tech Computer Science & Engineering student at Dr. C. V. Raman University, Chhattisgarh, with interests in software development, embedded systems, AI, IoT, and technology-led problem solving.

BLink reflects an interest in building practical communication infrastructure for challenging connectivity conditions. The project has been developed collaboratively with **Ashutosh Rath** and is being presented in the **Odiapreneur 3.0** context at **IIT Bhubaneswar**.

## Team

- **Jaswant Prakash Tiwari** — Project lead / development
- **Ashutosh Rath** — Collaborator

Please update role descriptions to match the team's agreed attribution.

## Getting started

A proposed ESP-NOW one-hop broadcast starter sketch for three ESP32 nodes is included in [`src/esp32_espnow_broadcast/`](src/esp32_espnow_broadcast/). It is a reference implementation to test and adapt; it should not be presented as the exact original demo firmware unless it matches the team's actual build.

Flash the same sketch to all three boards, changing `NODE_ID` to 1, 2, and 3. The sketch targets Arduino-ESP32 core 3.x. Follow the folder README for setup and testing.

This starter demonstrates one-hop broadcast only. It does not implement multi-hop mesh routing, store-and-forward, encryption, phone integration, or a gateway.

See [`hardware/README.md`](hardware/README.md) and [`src/README.md`](src/README.md).

## Safety, privacy, and limitations

- BLink is an experimental prototype, not a certified emergency communications product.
- Do not rely on it as the sole method for contacting emergency services.
- Do not transmit sensitive personal or medical information in an unsecured test build.
- Radio range and reliability depend on hardware, environment, interference, antenna configuration, and local regulations.
- Any deployment involving public alerts, emergency response, or personal data requires appropriate testing, security review, permissions, and legal/regulatory review.

## Contributing

See [`CONTRIBUTING.md`](CONTRIBUTING.md). Contributions should include reproducible test steps and clearly identify whether a feature is implemented, experimental, or proposed.

## Intellectual property and reuse

This repository is initially published with **no open-source license grant**. See [`LICENSE-NOTICE.md`](LICENSE-NOTICE.md). If you intend to open-source the firmware or documentation, choose and add an appropriate license only after considering ownership, team permissions, and any applicable competition or institutional IP terms.

## Acknowledgements

Thanks to everyone who has supported the team's learning, experimentation, and participation in student innovation activities.

---

**BLink — exploring communication that can keep moving when connectivity cannot.**

Updates on 22nd DEC
