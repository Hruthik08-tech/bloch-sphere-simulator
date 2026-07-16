# Bloch Sphere Simulation

A small C-based interactive visualization of a qubit on a Bloch sphere using raylib.

## Description

This project provides a simple 3D simulation for visualizing a qubit state on a Bloch sphere. The program renders the sphere, coordinate axes, and the current qubit state, and allows the user to apply common single-qubit gates through keyboard input.


## Demo / Screenshots
<img width="1203" height="737" alt="Screenshot from 2026-07-16 18-18-28" src="https://github.com/user-attachments/assets/59b874e6-4bcb-4804-8c87-cc4f13f2fc43" />


## Key Features

- Interactive 3D Bloch sphere visualization
- Keyboard-controlled application of Pauli and phase gates
- Reset to the initial state
- Labels for common basis-state directions
- Local build and run support through a Makefile

## Technology Stack

- C
- raylib
- Make

## Installation

### Linux

```bash
sudo apt update
sudo apt install build-essential libraylib-dev
``` 

```bash
git clone <repository-url>
cd "Bloch Sphere Simulation"
make
make run
```

### Windows

Install a C toolchain such as MSYS2 or MinGW and install raylib. Then run:

```bash
git clone <repository-url>
cd "Bloch Sphere Simulation"
make
make run
```

### macOS

Install Xcode Command Line Tools and Homebrew packages for raylib, then run:

```bash
brew install raylib
``` 

```bash
git clone <repository-url>
cd "Bloch Sphere Simulation"
make
make run
```

### WSL

Inside WSL, install the Linux dependencies first:

```bash
sudo apt update
sudo apt install build-essential libraylib-dev
```

Then run:

```bash
git clone <repository-url>
cd "Bloch Sphere Simulation"
make
make run
```

## Usage

Run the program with:

```bash
make run
```

Use the following keys to apply gates:

- `X` — Pauli-X gate
- `Y` — Pauli-Y gate
- `Z` — Pauli-Z gate
- `S` — Phase-S gate
- `T` — Phase-T gate
- `I` — Reset to the initial state

## Project Structure

```text
Bloch Sphere Simulation/
├── main.c
├── Makefile
└── README.md
```

## References 
https://github.com/raysan5/raylib/tree/master/examples


## Known Limitations

- The simulation currently supports a small set of single-qubit gates.
- The visualization is intentionally simple and focused on clarity rather than advanced graphics.
