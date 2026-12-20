# BLink Development Roadmap

This roadmap is a planning document, not a statement that these features are already complete.

## Phase 1 — Stable ESP32 demonstration
- [ ] Publish the three-node broadcast firmware
- [ ] Document board variants, wiring, and flashing steps
- [ ] Record repeatability and range tests
- [ ] Add a demo video and photographs

## Phase 2 — Message protocol
- [ ] Define a compact message format
- [ ] Add unique message identifiers
- [ ] Add timestamps / expiry and payload limits
- [ ] Add duplicate suppression and basic acknowledgements
- [ ] Document packet loss and retry behavior

## Phase 3 — Multi-node forwarding
- [ ] Implement controlled relay behavior
- [ ] Add hop limits and message expiry
- [ ] Test relay behavior across multiple nodes
- [ ] Measure delivery success under repeatable conditions

## Phase 4 — Security and privacy
- [ ] Define device identity and onboarding
- [ ] Implement sender authentication
- [ ] Design and implement encryption
- [ ] Test replay resistance and key handling
- [ ] Review data minimization and retention

## Phase 5 — Client and gateway experiments
- [ ] Evaluate a smartphone client
- [ ] Prototype an optional laptop gateway
- [ ] Define which messages may cross to the internet
- [ ] Add gateway authentication and audit controls

## Phase 6 — Emergency workflow research
- [ ] Define a limited SOS message format
- [ ] Design consent, escalation, and abuse safeguards
- [ ] Validate with relevant domain experts
- [ ] Do not claim operational emergency-service integration without a formal, tested integration
