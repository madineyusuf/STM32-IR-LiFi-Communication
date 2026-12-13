# STM32 Infrared (IR) Optical Communication (Li-Fi)

A point-to-point wireless optical communication system built with two **STM32** microcontrollers using **940 nm Infrared (IR)** light and **Manchester encoding** (IEEE 802.3). The system transmits ASCII text strings (minimum 10 characters) over an air gap of **15+ cm** at a data rate of **10 kbit/s**.

---

## 📁 Repository Structure

```text
├── TX_Transmitter/          # PlatformIO project for the STM32 Transmitter (TX)
├── RX_Receiver/             # PlatformIO project for the STM32 Receiver (RX)
├── Hardware_Simulations/    # Circuit schematics and LTspice/Proteus simulations
├── Docs/                    # Breadboard photos, signal captures, and final report
└── README.md                # Project documentation and protocol specification
