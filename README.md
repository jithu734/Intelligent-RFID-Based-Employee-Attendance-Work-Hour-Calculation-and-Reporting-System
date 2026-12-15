# 📇 Intelligent RFID-Based Employee Attendance, Work-Hour Calculation and Reporting System

![Platform](https://img.shields.io/badge/Platform-LPC2148%20(ARM7)-blue)
![Language](https://img.shields.io/badge/Language-Embedded%20C%20%7C%20C-orange)
![IDE](https://img.shields.io/badge/IDE-Keil%20µVision-green)
![PC](https://img.shields.io/badge/PC-Linux-lightgrey)
![Status](https://img.shields.io/badge/Status-Educational%20Project-brightgreen)

**ATTENDIFY-RFID** is an attendance system built on the **LPC2148 (ARM7)** microcontroller with a Linux PC application. Scan a card, and the system marks IN or OUT, counts the working hours and keeps the records.

---

## 🚀 Project at a Glance

| | |
|---|---|
| **What it does** | Scan card → mark IN/OUT → total hours → report |
| **Brain** | LPC2148 with on-chip RTC |
| **Input** | RFID reader, 4x4 keypad, menu switch |
| **Output** | 16x2 LCD and PC terminal |
| **Language / Tools** | Embedded C, C, Keil µVision, Flash Magic, GCC |

---

## 📑 Table of Contents

- [Abstract](#-abstract)
- [Problem Statement](#-problem-statement)
- [Aim and Objectives](#-aim-and-objectives)
- [Features](#-features)
- [Block Diagram](#-block-diagram)
- [Hardware Requirements](#-hardware-requirements)
- [Software Requirements](#-software-requirements)
- [Pin Mapping](#-pin-mapping)
- [Circuit Connections](#-circuit-connections)
- [Getting Started](#-getting-started)
- [Firmware Architecture](#-firmware-architecture)
- [Project Workflow](#-project-workflow)
- [Output Gallery](#-output-gallery)
- [Menu System and Keypad](#-menu-system-and-keypad)
- [Serial Communication](#-serial-communication)
- [Work-Hour Calculation](#-work-hour-calculation)
- [Troubleshooting](#-troubleshooting)
- [Project Structure](#-project-structure)
- [Technical Specifications](#-technical-specifications)
- [Applications and Advantages](#-applications-and-advantages)
- [Known Limitations](#-known-limitations)
- [Future Enhancements](#-future-enhancements)
- [Abbreviations](#-abbreviations)
- [Author](#-author)

---

## 📖 Abstract

**ATTENDIFY-RFID** identifies each employee with an RFID card. The LPC2148 reads the card, takes the time from its on-chip RTC and sends both to a Linux PC over UART. The PC toggles IN/OUT, calculates working hours and replies, and the LCD shows the result. An admin card opens the menu to add, delete or edit employees.

Paper registers are slow, easy to misuse and hard to total at the end of the month. This system replaces them with RFID cards. A scan records the time, the PC calculates the working hours, and reports are ready from the admin menu.

---

## 📋 Problem Statement

Manual attendance leads to copying errors, late reports and unclear IN/OUT records. A low-cost system is needed that identifies employees, timestamps entry and exit, totals several sessions and lets only an authorised card manage records.

| Existing system | Proposed system |
|---|---|
| Signatures in paper registers | RFID card scan |
| IN/OUT typed into spreadsheets | IN/OUT toggled automatically |
| Hours calculated by hand | Hours and reports calculated by the PC |
| Anyone with the file can edit | Admin card opens the management menu |

---

## 🎯 Aim and Objectives

**Aim:** a contactless, admin-controlled attendance terminal with automatic work-hour calculation and Linux-based reporting.

- Record employee IN and OUT times automatically
- Calculate total working hours for each day
- Let only an admin card add, edit or delete employees
- Produce daily and monthly attendance reports
- Keep records in simple files that open in any spreadsheet

---

## ✨ Features

| Feature | Description |
|---|---|
| **Contactless attendance** | RFID card marks IN and OUT |
| **Work-hour totals** | Up to 4 sessions a day, added automatically |
| **Duplicate protection** | The same card is ignored for 5 seconds |
| **Admin mode** | Add, edit and delete employees on the PC |
| **Keypad menu** | Save up to 5 admin cards and set the RTC |
| **Reports** | Daily and monthly, per employee |
| **Interrupt driven** | UART1 for the reader, EINT0 for the menu |

---

## 🧩 Block Diagram

<p align="center">
  <img src="Output_Photes/attendify_rfid.png" alt="Block diagram" width="900">
</p>

---

## 🔧 Hardware Requirements

| Component | Notes | Qty |
|---|---|:---:|
| LPC2148 development board | ARM7TDMI-S with on-chip RTC | 1 |
| RFID reader | Serial output, 9600 baud | 1 |
| RFID cards | Admin and employee cards | As needed |
| 16x2 LCD | HD44780 compatible, 4-bit mode | 1 |
| 4x4 matrix keypad | Menu and number entry | 1 |
| Push button | EINT0 menu switch | 1 |
| AT24C256 EEPROM | Admin card storage | 1 |
| MAX232 | PC serial link | 1 |
| USB serial adapter | PC connection and testing | 1 |
| Potentiometer | LCD contrast | 1 |
| Linux PC | Runs the attendance program | 1 |

---

## 💻 Software Requirements

| Tool | Purpose |
|---|---|
| Keil µVision | Build the firmware |
| Flash Magic | Program the LPC2148 |
| GCC | Build the PC program |
| Serial terminal | Check the serial links |

---

## 📌 Pin Mapping

| Function | LPC2148 pin | Direction |
|---|---|---|
| PC link TXD0 / RXD0 | P0.0 / P0.1 | Out / In |
| EEPROM SCL / SDA | P0.2 / P0.3 | I2C |
| RFID reader RXD1 | P0.9 | In |
| LCD D4-D7 | P0.12 - P0.15 | Out |
| LCD RS / EN | P0.17 / P0.18 | Out |
| Menu switch (EINT0) | P0.16 | In |
| Keypad rows | P1.16 - P1.19 | Out |
| Keypad columns | P1.20 - P1.23 | In |

---

## 🔌 Circuit Connections

### ✅ 1. LCD

| LPC2148 | LCD |
|---|---|
| P0.12 - P0.15 | D4 - D7 |
| P0.17 | RS |
| P0.18 | EN |
| GND | R/W and GND |
| Potentiometer | V0 |

### ✅ 2. Keypad

| LPC2148 | Keypad |
|---|---|
| P1.16 - P1.19 | Row 0 - Row 3 |
| P1.20 - P1.23 | Column 0 - Column 3 |

### ✅ 3. RFID reader and PC

| From | To |
|---|---|
| Reader TX | P0.9 (check the reader's voltage level) |
| P0.0 / P0.1 | MAX232, then the PC serial port |

### ✅ 4. EEPROM and switch

| From | To |
|---|---|
| P0.2 / P0.3 | SCL / SDA, each with a pull-up resistor |
| EEPROM A0, A1, A2 | GND (address 0x50) |
| P0.16 | Push button to GND |

---

## 🏁 Getting Started

### Step 1: Flash the controller

1. In Keil µVision, create a project for **LPC2148** and include the startup file.
2. Add the controller `.c` and `.h` files.
3. Enable **Create HEX File** and build.
4. Put the board in ISP mode and flash the HEX file with Flash Magic.

### Step 2: Run the PC program

```bash
gcc main_pc.c admin.c attendance.c employee_db.c report.c serial_port.c -o attendance
./attendance
```

The program uses `/dev/ttyUSB0`. Change it in `main_pc.c` if needed.

### Step 3: First use

| # | What to do | What you should see |
|---|---|---|
| 1 | Power on | Project name, then the clock |
| 2 | Press the menu switch, choose `1`, scan a card into slot `0` | `card saved with 0` |
| 3 | After the menu closes, scan the admin card | Admin menu on the PC |
| 4 | Choose `a` and scan an employee card | `card_added successfully` |
| 5 | Choose `q`, then scan the employee card | `IN RECORDE` |

---

## 🧱 Firmware Architecture

```mermaid
flowchart TB
    subgraph APP["Application layer"]
        A1[main_controller.c]
        A2[menu.c]
        A3[Admin mode]
    end
    subgraph DRV["Driver layer"]
        D1[LCD, I2C, EEPROM]
        D2[Keypad]
        D3[RTC and timers]
        D4[UART0 and UART1]
        D5[EINT0]
    end
    subgraph HW["LPC2148 hardware"]
        H1[GPIO]
        H2[I2C]
        H3[RTC and timers]
        H4[UARTs]
        H5[VIC]
    end
    APP --> DRV
    D1 --> H1
    D1 --> H2
    D2 --> H1
    D3 --> H3
    D4 --> H4
    D4 --> H5
    D5 --> H5
```

---

## 🔄 Project Workflow

The project is two programs that talk over a serial cable. The **controller** reads cards and drives the LCD. The **PC** holds the employee records and decides IN or OUT.

### 1. Controller flow (`main_controller.c`)

```mermaid
flowchart TD
    A([Power on]) --> B["drivers_init(): LCD, keypad, RTC, timers, interrupt, UARTs"]
    B --> C["Show time and date"]
    C --> D{Menu switch pressed?}
    D -- Yes --> E["menu(): admin card or RTC setting"]
    E --> F{Card received?}
    D -- No --> F
    F -- No --> C
    F -- Yes --> G{"card_check(): admin card?"}
    G -- Yes --> H["Send A, wait for r"]
    H --> I["admin_mode(): wait for PC commands"]
    G -- No --> J["Send U, time, date"]
    J --> K["Wait for r and the result"]
    K --> L["Show result on LCD"]
    I --> C
    L --> C
```

If the PC does not answer within 3 seconds, the LCD shows `pc not connected`.

### 2. PC flow (`main_pc.c`)

```mermaid
flowchart TD
    A([Start]) --> B["serialOpen(): /dev/ttyUSB0, 9600"]
    B --> C["read_data(): load EMP_DATA_BASE"]
    C --> D["show_users()"]
    D --> E["read_card(): wait for a frame, reply r"]
    E --> F{First letter}
    F -- A --> G["admin_menu()"]
    F -- U --> H["user_data()"]
    G --> I["load_data(): save database"]
    H --> I
    I --> E
```

### 3. Attendance flow (`attendance.c`)

```mermaid
flowchart TD
    A["Employee card received"] --> B["New day? reset status and totals"]
    B --> C{"Same card within 5 s?"}
    C -- Yes --> D["Reply d: duplicate"]
    C -- No --> E{"Card registered?"}
    E -- No --> F["Reply n: not found"]
    E -- Yes --> G{"Currently IN?"}
    G -- Yes --> H["Reply o, add duration to total"]
    H --> I["Update session log and day CSV"]
    G -- No --> J{"4 sessions used?"}
    J -- Yes --> K["Reply f: limit reached"]
    J -- No --> L["Reply i, update day CSV"]
```

### 4. Admin flow (add, delete, edit)

```mermaid
sequenceDiagram
    participant U as Admin
    participant C as Controller
    participant P as PC
    U->>C: Scan admin card
    C->>P: A + card number
    P->>C: r
    U->>P: Choose a, d or e
    P->>C: c (scan a card)
    U->>C: Scan employee card
    C->>P: C + card number
    P->>C: r
    U->>P: Enter or change details
    P->>C: a, d or e (done)
    U->>P: q
    P->>C: q (exit admin mode)
```

Reports (`r`) run only on the PC.

### System architecture

```mermaid
flowchart LR
    subgraph IN["Inputs"]
        R[RFID reader]
        K[4x4 keypad]
        S[Menu switch]
    end
    subgraph MCU["LPC2148 controller"]
        F[Firmware]
        T[On-chip RTC]
    end
    subgraph OUT["Output and storage"]
        L[16x2 LCD]
        E[(I2C EEPROM)]
    end
    subgraph PC["Linux PC"]
        A[Attendance program]
        D[(Database and CSV files)]
    end
    R -- UART1 --> F
    K --> F
    S -- EINT0 --> F
    T --> F
    F --> L
    F <-- I2C --> E
    F <-- UART0 --> A
    A <--> D
```

### Data flow

```mermaid
flowchart LR
    E([Employee]) -- card --> C[Read card]
    C -- "card, time, date" --> M[Mark IN or OUT]
    DB[(EMP_DATA_BASE)] <--> M
    M --> DAY[(Day CSV)]
    M --> LOG[(attendance_log.csv)]
    M -- result --> LCD[LCD message]
    LOG --> REP[Build report]
    REP --> AD([Admin])
```

### Employee status

```mermaid
stateDiagram-v2
    [*] --> OUT
    OUT --> IN : scan, under 4 sessions
    IN --> OUT : scan, add working time
    OUT --> OUT : scan after 4 sessions, rejected
```

### Controller states

```mermaid
stateDiagram-v2
    [*] --> Idle
    Idle --> KeypadMenu : menu switch
    KeypadMenu --> Idle : exit or timeout
    Idle --> CardCheck : card scanned
    CardCheck --> AdminMode : admin card, PC replies
    CardCheck --> Employee : other card
    AdminMode --> Idle : q from PC
    Employee --> Idle : result shown or no reply
```

---

## 📸 Output Gallery

> Simulated output with sample data, drawn from the source code.

### PC side

<p align="center">
  <img src="Output_Photes/pc_1_attendance.png" alt="PC output" width="900">
</p>

<p align="center">
  <img src="Output_Photes/pc_2_admin.png" alt="PC output" width="900">
</p>

<p align="center">
  <img src="Output_Photes/pc_3_reports.png" alt="PC output" width="900">
</p>

### LCD side

<p align="center">
  <img src="Output_Photes/lcd_1_attendance.png" alt="LCD output" width="900">
</p>

<p align="center">
  <img src="Output_Photes/lcd_2_admin.png" alt="LCD output" width="900">
</p>

<p align="center">
  <img src="Output_Photes/lcd_3_keypad.png" alt="LCD output" width="900">
</p>

---

## 🔢 Menu System and Keypad

```mermaid
flowchart TD
    N[Clock display] -->|menu switch| M[Main menu]
    M -->|1| A[Admin change]
    M -->|2| R[RTC change]
    M -->|c| N
    A -->|1| E[Enter card ID]
    A -->|2| S[Scan card]
    R --> F[Minute, hour, date, month, year, weekday]
```

| | Column 0 | Column 1 | Column 2 | Column 3 |
|---|:---:|:---:|:---:|:---:|
| **Row 0** | `1` | `2` | `3` | `*` |
| **Row 1** | `4` | `5` | `6` | `-` |
| **Row 2** | `7` | `8` | `9` | `+` |
| **Row 3** | `c` | `0` | `=` | `/` |

`/` confirms a value, `=` deletes the last digit and `c` cancels or exits.

---

## 📡 Serial Communication

### RFID frame

The reader sends 10 bytes for each card.

| Byte | Content |
|---|---|
| 1 | Start byte `0x02` |
| 2-9 | Card number, 8 ASCII digits |
| 10 | End byte `0x03` |

### Serial protocol

| Direction | Message | Meaning |
|-----------|---------|---------|
| Controller to PC | `A` + 8 digits + `$` | Admin card |
| Controller to PC | `U` + 8 digits + `$` + time + date | Employee card |
| Controller to PC | `C` + 8 digits + `$` | Card scanned in admin mode |
| PC to controller | `r` | Frame received |
| PC to controller | `i` `o` `n` `d` `f` | IN, OUT, not found, duplicate, limit |
| PC to controller | `c` `a` `d` `e` `q` | Scan, added, deleted, edited, quit |

### Data files (on the PC)

| File | Contents |
|------|----------|
| `EMP_DATA_BASE` | Name, card, employee ID, in, out, total, status |
| `DD_MM_YYYY_AT.CSV` | One row per employee with the day's IN-OUT sessions and total |
| `attendance_log.csv` | One row per completed session, used for reports |

---

## 🧮 Work-Hour Calculation

Each session is OUT time minus IN time, and every session is added to the day's total.

| Session | IN | OUT | Duration | Total |
|---------|----|-----|----------|-------|
| 1 | 09:00 | 10:30 | 01:30 | 01:30 |
| 2 | 11:00 | 12:00 | 01:00 | 02:30 |

---

## 🚑 Troubleshooting

| Problem | What to check |
|---|---|
| LCD blank | Contrast potentiometer and power |
| `pc not connected` | PC program running, cable and port |
| Port permission denied | `sudo usermod -aG dialout $USER`, then log in again |
| `PC ERROR` on employee scan | `time_stamp()` must send the date as well as the time |
| Freezes after a scan | EEPROM wiring and I2C pull-ups |
| Admin card not accepted | Save it again from the keypad menu |

---

## 📁 Project Structure

```
├── README.md
├── Output_Photes/
├── main_controller.c, menu.c, keypad.c, timers.c, ext_interrupt.c
├── rfid_uart1.c, pc_comm_uart0.c, lcd_i2c_eeprom.c, RTC.C
├── defines.h, project.h
├── main_pc.c, admin.c, attendance.c, employee_db.c
└── report.c, serial_port.c, uart.h
```

---

## 🔍 Technical Specifications

| Parameter | Value |
|---|---|
| Microcontroller | LPC2148 (ARM7TDMI-S) |
| Peripheral clock | 15 MHz |
| UART0 and UART1 | 9600 baud, 8N1 |
| Interrupts | EINT0 (VIC slot 0), UART1 (VIC slot 1) |
| Timers | Timer0: delay and PC timeout. Timer1: menu timeout |
| PC reply timeout | 3 seconds |

| Interface | Function |
|---|---|
| UART1 with VIC interrupt | Receive RFID bytes |
| UART0 | Exchange data with the PC |
| I2C | EEPROM read and write |
| RTC | Timestamp scans |
| EINT0 | Request the keypad menu |
| GPIO | Keypad and LCD |

---

## 🏢 Applications and Advantages

- Offices and small companies
- Colleges and training centres
- Factories and workshops
- Laboratories and libraries

- Quick, contactless marking
- Working hours are totalled automatically
- Low-cost hardware
- Records are kept on your own PC, with no internet needed

---

## 🚧 Known Limitations

- The PC program must be running to mark attendance
- A card number starting with `0` is changed when saved, so it is not recognised
- Restarting the PC program can carry over the previous day's status and total
- The keypad menu accepts years only up to 2026
- A shared card allows proxy attendance
- The RTC needs backup power to keep time through a power failure
- A missed scan reverses the following IN/OUT records

---

## 🚀 Future Enhancements

- Handle night shifts that cross midnight
- Support full names with spaces
- Show a clear LCD message when an admin action fails
- Add a PIN or fingerprint as a second check
- Move records to SQLite with backups
- Use separate IN and OUT readers
- Store scans while the PC is offline
- Add shift, late-arrival and overtime reports

---

## 🔑 Abbreviations

| Term | Full form |
|---|---|
| RFID | Radio Frequency Identification |
| RTC | Real-Time Clock |
| UART | Universal Asynchronous Receiver Transmitter |
| I2C | Inter-Integrated Circuit |
| EEPROM | Electrically Erasable Programmable Read-Only Memory |
| EINT0 | External Interrupt 0 |
| ISR | Interrupt Service Routine |
| GPIO | General Purpose Input/Output |
| CSV | Comma-Separated Values |

---

## 👤 Author

**Jithendra Sadineni**
