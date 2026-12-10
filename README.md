# Intelligent RFID-Based Employee Attendance, Work-Hour Calculation and Reporting System

An RFID attendance system built with an **LPC21xx ARM7** controller and a **Linux PC application** written in C. Employees scan a card to mark IN and OUT. The PC stores the records and prints daily and monthly reports.

## Introduction

Paper registers are slow, easy to misuse and hard to total at the end of the month. This system replaces them with RFID cards. A scan records the time, the PC calculates the working hours, and reports are ready from the admin menu.

## Objectives

- Record employee IN and OUT times automatically
- Calculate total working hours for each day
- Let only an admin card add, edit or delete employees
- Produce daily and monthly attendance reports
- Keep records in simple files that open in any spreadsheet

## Features

- IN / OUT marking, up to 4 sessions a day, with total working time
- Duplicate scan protection (5 seconds)
- Admin card mode: add, edit and delete employees from the PC terminal
- Up to 5 admin cards stored in I2C EEPROM, managed from the keypad
- RTC clock on a 16x2 LCD, adjustable from the keypad
- Daily CSV sheet, session log, and daily / monthly reports

## Block Diagram

![Block diagram](Output_Photes/block_diagram.svg)

## System Diagrams

### System architecture

```mermaid
flowchart LR
    subgraph IN["Inputs"]
        R[RFID reader]
        K[4x4 keypad]
        S[Menu switch]
    end
    subgraph MCU["LPC21xx controller"]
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

## Work-Hour Calculation

Each session is OUT time minus IN time, and every session is added to the day's total.

| Session | IN | OUT | Duration | Total |
|---------|----|-----|----------|-------|
| 1 | 09:00 | 10:30 | 01:30 | 01:30 |
| 2 | 11:00 | 12:00 | 01:00 | 02:30 |

## Hardware

| Part | Connection |
|------|------------|
| RFID reader | UART1, RXD1 P0.9, 9600 baud |
| PC link | UART0, P0.0 / P0.1, 9600 baud |
| 16x2 LCD (4-bit) | D4-D7 P0.12-P0.15, RS P0.17, EN P0.18 |
| I2C EEPROM (0x50) | SCL P0.2, SDA P0.3 |
| 4x4 keypad | Rows P1.16-P1.19, columns P1.20-P1.23 |
| Menu switch | EINT0, P0.16 |

## Source Files

| Side | Files |
|------|-------|
| Controller | `main_controller.c`, `rfid_uart1.c`, `pc_comm_uart0.c`, `lcd_i2c_eeprom.c`, `keypad.c`, `menu.c`, `RTC.C`, `timers.c`, `ext_interrupt.c`, `defines.h`, `project.h` |
| PC | `main_pc.c`, `admin.c`, `attendance.c`, `employee_db.c`, `report.c`, `serial_port.c`, `uart.h` |

## Build and Run

**Controller:** add the controller files to a Keil µVision project for your LPC21xx chip, build, and flash the HEX file.

**PC:**

```bash
gcc main_pc.c admin.c attendance.c employee_db.c report.c serial_port.c -o attendance
./attendance
```

The program uses `/dev/ttyUSB0`. Change it in `main_pc.c` if your port is different.

## How It Works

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

### 5. Keypad menu (`menu.c`)

- **Admin change:** type or scan a card number and save it in EEPROM slot 0-4.
- **RTC change:** set minute, hour, date, month, year and weekday.
- Keys: `/` is enter, `=` is backspace, `c` is exit.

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

## Output

Simulated output with sample data, drawn from the source code.

### PC side

![Startup and Attendance](Output_Photes/pc_1_attendance.png)

![Admin Mode](Output_Photes/pc_2_admin.png)

![Reports](Output_Photes/pc_3_reports.png)

### LCD side

![Startup and Attendance](Output_Photes/lcd_1_attendance.png)

![Admin Card Mode](Output_Photes/lcd_2_admin.png)

![Keypad Menu and RTC](Output_Photes/lcd_3_keypad.png)

## Requirements

| Hardware | Software |
|----------|----------|
| LPC21xx (ARM7) board | Keil µVision |
| RFID reader with serial output, and cards | A flashing tool such as Flash Magic |
| 16x2 LCD, 4x4 keypad, push switch | GCC on Linux |
| I2C EEPROM | |
| USB to serial adapter and Linux PC | |

## Applications

- Offices and small companies
- Colleges and training centres
- Factories and workshops
- Laboratories and libraries

## Advantages

- Quick, contactless marking
- Working hours are totalled automatically
- Low-cost hardware
- Records are kept on your own PC, with no internet needed

## Limitations

- The PC program must be running to mark attendance
- A card number starting with `0` is changed when saved, so it is not recognised
- Restarting the PC program can carry over the previous day's status and total
- The keypad menu accepts years only up to 2026

## Future Improvements

- Handle night shifts that cross midnight
- Support full names with spaces
- Show a clear LCD message when an admin action fails
