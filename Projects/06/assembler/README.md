# Assembler

This directory contains the implementation of the **Hack Assembler** developed as part of the Nand2Tetris course.

The assembler translates Hack assembly language (`.asm`) into 16-bit machine code (`.hack`) executable by the Hack computer.

## Features

* Translation of A-instructions (`@value`)
* Translation of C-instructions (`dest=comp;jump`)
* Symbol resolution
* Label handling
* Variable allocation
* Two-pass assembly process

## Purpose

The assembler serves as the software bridge between human-readable assembly programs and the Hack computer's machine language, enabling execution on the CPU implemented elsewhere in this repository.

This implementation follows the specification presented in *The Elements of Computing Systems* by Noam Nisan and Shimon Schocken.

