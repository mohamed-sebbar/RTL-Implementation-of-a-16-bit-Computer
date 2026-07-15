![C](https://img.shields.io/badge/C-17-blue)
![HDL](https://img.shields.io/badge/HDL-Hack-green)
![Computer Architecture](https://img.shields.io/badge/Computer%20Architecture-Nand2Tetris-orange)
![License](https://img.shields.io/badge/License-MIT-yellow.svg)

# Nand2Tetris — Building a Computer from First Principles

> **Implementation of the Hack computer platform developed throughout the Nand2Tetris course, progressing from elementary logic gates to a complete 16-bit computer architecture, a two-pass assembler, and a stack-based virtual machine translator written in C.**

---

## Contents

- [Overview](#overview)
- [Project Evolution](#project-evolution)
- [Repository Structure](#repository-structure)
- [Hardware](#hardware)
- [Machine Language](#machine-language)
- [Hack Assembler](#hack-assembler)
- [Virtual Machine Translator](#virtual-machine-translator)
- [Implemented Projects](#implemented-projects)
- [Technologies](#technologies)
- [Project Status](#project-status)
- [References](#references)
- [License](#license)
- [Author](#author)
- [Contact](#contact)

---

# Overview

This repository contains my complete implementation of the first part of the **Nand2Tetris (From NAND to Tetris)** course.

The objective of the project is to understand how modern computers work by constructing them from the ground up, beginning with a single **NAND gate** and progressively building increasingly complex hardware and software systems.

The repository includes:

- Digital logic circuits
- Arithmetic circuits
- Sequential memory
- A complete 16-bit Hack CPU
- The Hack computer architecture
- A two-pass assembler written in C
- A stack-based virtual machine translator written in C

Each project was validated using the official Nand2Tetris testing framework.

This repository will continue to evolve beyond the original Nand2Tetris implementation. See [Project Status](#project-status) for more info.

---

## Project Evolution

The following diagram illustrates the progressive construction of the Hack computer platform, from elementary digital logic to a complete software toolchain.

<p align="center">
    <img src="Documentation/Architecture/project-evolution.png" alt="Hack Computer System Evolution" width="1000">
</p>

---

# Repository Structure

```text
Gate-Level-Implementation-of-a-16-bit-Computer
│
├── Projects
│   ├── 01
│   ├── 02
│   ├── 03
│   ├── 04
│   ├── 05
│   ├── 06
│   │   └── assembler
│   ├── 07
│   │   └── vm-translator
│   └── 08
│
├── Digital Lab
│   ├── Arithmetic Lab
│   ├── Basic Logic Gates Lab
│   └── Memory Lab
│
├── Documentation
│   ├── Architecture
│   └── Gate Level Diagrams
│
├── README.md
└── LICENSE
```

Quick access:

- 📁 [Projects](Projects/)
- 📁 [Digital Lab](Digital%20lab/)
- 📁 [Documentation](Documentation/)

---

# Hardware

Projects **1–5** implement the complete Hack hardware platform using the Hardware Description Language (HDL).

Implemented components include:

- Logic Gates
- Multiplexers
- Demultiplexers
- Arithmetic Logic Unit (ALU)
- Registers
- Program Counter
- RAM Hierarchy
- CPU
- Memory
- Complete Computer

Every project contains the HDL implementations together with the official testing scripts (`.tst`), expected outputs (`.cmp`) and execution outputs (`.out`) used for functional verification.

---

# Machine Language

Project 4 introduces programming directly in Hack Assembly language.

Included programs:

- Fill
- Mult

Project 6 also contains additional assembly programs used during assembler development and validation.

---

# Hack Assembler

Project 6 contains a complete **two-pass Hack Assembler** written in C.

Main features:

- Symbol table
- Dynamic variable allocation
- Label resolution
- A-instruction translation
- C-instruction translation
- File parsing
- Syntax validation
- Binary code generation

Input

```text
Program.asm
```


Output

```text
Program.hack
```

---

# Virtual Machine Translator

Projects **7** and **8** implement a complete Hack Virtual Machine Translator written in C.

Implemented functionality includes:

- Arithmetic commands
- Logical commands
- Memory access
- Labels
- Conditional branching
- Function declarations
- Function calls
- Returns
- Bootstrap initialization

Translation pipeline

```text
Program.vm
        │
        ▼
VM Translator
        │
        ▼
Program.asm
        │
        ▼
Hack Assembler
        │
        ▼
Program.hack
```

---

# Implemented Projects

| Project | Description | Status |
|----------|-------------|:------:|
| 01 | Boolean Logic | ✅ |
| 02 | Boolean Arithmetic | ✅ |
| 03 | Sequential Logic | ✅ |
| 04 | Machine Language | ✅ |
| 05 | Computer Architecture | ✅ |
| 06 | Hack Assembler (C) | ✅ |
| 07 | VM Translator I (C) | ✅ |
| 08 | VM Translator II (C) | ✅ |

---

# Technologies

- C
- HDL (Hardware Description Language)
- Hack Assembly Language
- Visual Studio Code
- Git
- GitHub

---


## Project Status

🟢 Completed
- Hardware Description Language (HDL) implementation
- Logic gate library
- Arithmetic components
- Sequential logic and memory hierarchy
- CPU implementation
- Computer implementation
- Assembler
- VM Translator (Part I)
- Digital Lab schematics

🟡 In Progress
- Documentation and architecture diagrams

⚪ Planned
- FPGA implementation
- FPGA timing/resource analysis
- Open-source ASIC implementation

---

# References

This project follows the educational material presented in:

**Nand2Tetris — Building a Modern Computer from First Principles**

by

- Noam Nisan
- Shimon Schocken

---

# License

This repository contains **my personal implementations** of the Nand2Tetris projects.

The original course materials remain the intellectual property of their respective authors.

My original source code is released under the **MIT License**.

See [LICENSE](LICENSE)  for details.

---

## Author

**Mohamed Sebbar**

Master's Degree in Computer Engineering and Embedded Systems

Faculty of Sciences, Agadir, Morocco

---

## Contact

If you have questions about this project, or would like to discuss the design feel free to:

- Open an [Issue](../../issues).
- Connect with me on [LinkedIn](https://www.linkedin.com/in/mohamedsebbar/).
- Or contact me via [email](mailto:sebbar.mohamed66@gmail.com).
