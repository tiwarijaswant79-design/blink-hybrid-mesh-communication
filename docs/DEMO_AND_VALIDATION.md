# Demo and Validation Record

Use this document to record what the team actually demonstrates. Replace every bracketed prompt with verified details.

## Current demo summary

- Hardware: three ESP32 development boards
- Demonstration goal: local message broadcasting between nodes
- Firmware/framework: [add exact framework and version]
- Board variants: [add exact ESP32 variants]
- Radio / transport: [add exact transport]
- Test environment: [describe indoor/outdoor setup]

## Test record

| Test | Procedure | Expected result | Actual result | Status |
|---|---|---|---|---|
| Node startup | Power each of the three boards | Each node starts and is ready | [record] | [Pass/Fail/Not tested] |
| Local broadcast | Send a test message from one node | Other intended nodes receive it | [record] | [Pass/Fail/Not tested] |
| Repeated messages | Send multiple messages | Messages are handled consistently | [record] | [Pass/Fail/Not tested] |
| Range test | Increase separation gradually | Record distance and packet behavior | [record] | [Pass/Fail/Not tested] |
| Power-cycle | Restart one node | Record recovery behavior | [record] | [Pass/Fail/Not tested] |

## Evidence checklist

- [ ] Photo of all three ESP32 boards
- [ ] Wiring / power arrangement
- [ ] Firmware version and source commit
- [ ] Serial output from each node
- [ ] Test conditions and approximate distance
- [ ] Video of the actual demo
- [ ] Known issues and failed tests

## Reporting rule

Only mark a test as Pass when it has been performed and the result recorded. Distinguish measured results from estimates and future targets.
