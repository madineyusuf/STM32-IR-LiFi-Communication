# STM32 Infrared (IR) Optical Communication (Li-Fi)

A point-to-point wireless optical communication system built with two **STM32** microcontrollers using **940 nm Infrared (IR)** light and **Manchester encoding** (IEEE 802.3). The system transmits ASCII text strings (minimum 10 characters) over an air gap of **15+ cm** at a data rate of **10 kbit/s**.

---

##  Repository Structure

```text
├── TX_Transmitter/          # PlatformIO project for the STM32 Transmitter (TX)
├── RX_Receiver/             # PlatformIO project for the STM32 Receiver (RX)
├── Hardware_Simulations/    # Circuit schematics and LTspice/Proteus simulations
├── Docs/                    # Breadboard photos, signal captures, and final report
└── README.md                # Project documentation and protocol specification

```

---

##  Hardware Components

### Transmitter (TX)
* **Microcontroller:** STM32 development board 
* **Emitter:** 940 nm Infrared (IR) LED
* **Driver:** NPN / N-MOSFET switching transistor (2N2222 or 2N7000) + current-limiting resistor ($R_{LED}$)

### Receiver (RX)
* **Microcontroller:** STM32 development board
* **Sensor:** BPW34 PIN Photodiode (reverse-biased for fast switching response)
* **Transimpedance Amplifier (TIA):** MCP6002 single-supply (+3.3 V) Rail-to-Rail Op-Amp with feedback resistor ($R_F = 100\text{ k}\Omega$)
* **High-Pass Filter (HPF):** 1st-order RC filter ($R = 10\text{ k}\Omega$, $C = 100\text{ nF}$, cutoff frequency $f_c \approx 159\text{ Hz}$) to reject ambient DC light and 50/100 Hz mains hum

### Tools & Prototyping
* ST-Link V2 Programmer/Debugger
* Breadboards, jumper wires, DIP-8 IC socket, female pin headers, and perforated prototype board (pertinaks)

---

##  Communication Protocol

To ensure reliable clock recovery and noise immunity without external clock lines, both boards share the following physical and framing parameters:

* **Line Coding:** IEEE 802.3 Manchester Encoding
  * Logic `0` $\rightarrow$ High-to-Low transition (`1 -> 0`)
  * Logic `1` $\rightarrow$ Low-to-High transition (`0 -> 1`)
* **Data Rate:** $10\text{ kbit/s}$ ($20\text{ kHz}$ half-bit rate; $40\text{ kHz}$ RX sampling rate)
* **Packet Frame Format:**
  1. **Preamble:** `0xAA`, `0x55` (clock synchronization)
  2. **Start of Text (STX):** `0x02`
  3. **Payload:** ASCII message string ($\ge 10$ characters)
  4. **End of Frame:** `'\n'` (`0x0A`)

---

##  Getting Started (PlatformIO)

1. **Install Tools:** Open **VS Code** with the **PlatformIO IDE** extension installed.
2. **Open Project:**
   * For the transmitter, open `TX_Transmitter/` in PlatformIO.
   * For the receiver, open `RX_Receiver/` in PlatformIO.
3. **Connect ST-Link V2:** Wire `3.3V`, `GND`, `SWDIO`, and `SWCLK` to the target STM32 board.
4. **Build & Upload:** Click **PlatformIO: Upload** to flash the firmware.
5. **Run & Test:**
   * Align the IR LED and BPW34 photodiode at a distance of **15–20 cm**.
   * Open Serial Monitors (`115200 baud`) on both PCs, type a message of at least 10 characters into the TX terminal, and observe the decoded output on the RX terminal.

---

##  Team Roles
* **Transmitter (TX)-Feyza Yavuz:** UART input handling, Manchester encoding, 20 kHz timer interrupt, and IR LED driver circuit.
* **Receiver (RX)-Madina Yusupova:** Photodiode TIA & HPF analog front-end, 40 kHz ADC sampling, Manchester decoding, and UART terminal output.
