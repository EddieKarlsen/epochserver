# epochserver

A hobby project: a small IoT server written in C, loosely inspired by
AWS IoT Core. It is built as a single-threaded, cooperative runtime on top of
`epoll`, with a focus on security from the start.

The cooperative runtime design is inspired by
[Contiki-NG](https://github.com/contiki-ng/contiki-ng), the operating system
for IoT devices, whose event-driven, cooperatively scheduled processes show
how much can be done without threads.

> **Status:** early work in progress. Expect missing features, breaking
> changes and rough edges. This is a learning project, not production software.

## Goals

- **Cooperative runtime** – one thread, one `epoll` event loop, non-blocking
  sockets. Every connection is a small state machine that never blocks the
  others. The approach is inspired by Contiki-NG's event-driven processes.
- **Device communication** – talk to embedded devices (starting with
  ESP32-WROOM) using MQTT-style publish/subscribe messaging.
- **Device shadow** – the server keeps a *reported* state (what the device last
  said) and a *desired* state (what the user wants), similar to IoT Core's
  device shadows.
- **Security** – a TLS-like handshake built on [libsodium](https://libsodium.org)
  that authenticates devices by public key and protects against
  man-in-the-middle attacks, plus replay protection and per-session keys.

## How it works (planned)

```
 ESP32 ──┐
 ESP32 ──┼──► epoll event loop ──► connection table ──► device registry
 ESP32 ──┘        (1 thread)        (state machines)      (+ shadows)
```

- **Connection table** – fixed-size table of clients, each with its own
  state (`ACCEPTED → HANDSHAKE → ESTABLISHED → CLOSING`), buffers, session
  keys and nonces.
- **Device registry** – devices are known in advance. Identity is the device's
  public key; name and MAC address are informational only.

## Requirements

- Linux (uses `epoll`)
- GCC with C17 support
- libsodium (`sudo apt install libsodium-dev` on Debian/Ubuntu)
- make

## Building and running

```sh
cd Server
make            # debug build with ASan/UBSan
make release    # hardened, optimized build
make tsan       # ThreadSanitizer build
make run        # build and run (debug)
make clean
```

Build output ends up in `Server/build/<debug|release|tsan>/`.

## Registering devices

Copy the example file and add one device per line:

```sh
cp Server/devices.example.txt Server/devices.txt
```

```
# <public key, 64 hex chars>  <name>  <mac>
0000000000000000000000000000000000000000000000000000000000000000  sensor-kitchen  aa:bb:cc:dd:ee:ff
```

## Project layout

```
Server/
├── main.c                 # setup and event loop
├── include/               # headers
├── src/                   # connection table, device registry
├── devices.example.txt    # example device registry
└── makefile
```

## Roadmap

- [x] Build setup with sanitizers and hardening flags
- [x] Device registry loaded from file
- [ ] Connection table (alloc/free)
- [ ] Non-blocking accept/read/write loop
- [ ] Secure handshake (key exchange, authentication, replay protection)
- [ ] Encrypted message framing
- [ ] MQTT-style publish/subscribe
- [ ] Device shadow updates
- [ ] ESP32 client

## Acknowledgements

- [Contiki-NG](https://github.com/contiki-ng/contiki-ng) – inspiration for the
  event-driven, cooperative runtime.
- [AWS IoT Core](https://aws.amazon.com/iot-core/) – inspiration for device
  registry, MQTT messaging and device shadows.
- [libsodium](https://libsodium.org) – the cryptography library used for the
  handshake and message encryption.

## License

Licensed under the [MIT License](LICENSE).
