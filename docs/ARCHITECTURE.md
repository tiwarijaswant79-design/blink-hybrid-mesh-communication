# BLink — Architecture Notes

## 1. Purpose

BLink (BharatLink) explores a hybrid communication infrastructure for exchanging short messages when conventional internet or cellular connectivity is unavailable or unreliable.

## 2. Conceptual layers

### A. User / application layer
A future phone or desktop interface may allow users to compose messages, identify recipients, view delivery state, and initiate an SOS workflow.

### B. Local communication layer
Nearby participating devices exchange messages over a supported local radio transport. The current demonstrator uses three ESP32 boards for local broadcast experimentation.

### C. Relay and forwarding layer
The intended design may allow nodes to relay eligible messages and temporarily retain messages when the next hop is unavailable. Routing, duplicate suppression, expiry, hop limits, and acknowledgement behavior still need to be specified and validated.

### D. Gateway layer
An optional laptop or other connected node may bridge selected messages between the local network and an online service. The gateway must not be assumed to exist in the current ESP32 demo unless demonstrated.

## 3. Concept diagram

```text
       Local device / future mobile client
                      |
                 local radio
                      |
                 ESP32 Node A
                 /          \
          local link      local link
              /                \
        ESP32 Node B ---- ESP32 Node C
                              |
                       optional gateway
                              |
                           Internet
```

## 4. Message lifecycle to design

A robust implementation should define:
- Message identifier and origin identity
- Destination or broadcast scope
- Creation time and expiry / time-to-live
- Payload size limits
- Integrity protection
- Authentication and authorization
- Duplicate detection
- Acknowledgement and retry policy
- Relay permissions and hop limits
- Storage limits and deletion policy

## 5. Security design requirements

Before real-world use, the project should specify and test:
- Device identity and onboarding
- Authentication of senders
- End-to-end encryption, where appropriate
- Key generation, storage, rotation, and recovery
- Replay protection and message expiry
- Secure update process
- Abuse prevention for broadcast and SOS functions
- Privacy-preserving logs

Do not describe the current system as end-to-end encrypted until encryption has been implemented and independently tested.

## 6. Current implementation boundary

**Demonstrated:** three ESP32 boards used for local broadcast experimentation.

**Not established by the starter repository:** smartphone integration, multi-hop routing, reliable store-and-forward, laptop gateway, cloud bridge, end-to-end encryption, production-grade SOS, or integration with ambulance / government systems.

Update this document as each capability is implemented and tested.
