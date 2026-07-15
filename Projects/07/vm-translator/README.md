# VM Translator

This directory contains the implementation of the **Hack Virtual Machine (VM) Translator** developed as part of the Nand2Tetris course.

The VM Translator converts stack-based Virtual Machine commands into Hack assembly language, providing an abstraction layer between high-level software and the Hack computer architecture.

## Supported Components

* Arithmetic and logical operations
* Memory access commands (`push` / `pop`)
* Program flow commands
* Function calling mechanism
* Bootstrap code (when applicable)

## Purpose

The Virtual Machine bridges the gap between high-level languages and the Hack instruction set, allowing portable VM programs to be translated into executable assembly code for the Hack platform.

This implementation follows the specification presented in *The Elements of Computing Systems* by Noam Nisan and Shimon Schocken.

