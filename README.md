# CAT Engine (Computing–Algebra–Transform)

A Modular Command-Line Computational System with User-Centric Interface Design
ELEC2645 — Embedded Systems Project

Overview

The CAT Engine is a modular command-line computational environment that integrates matrix algebra, signal transforms, and a unified terminal interface.
Unlike traditional collection‐of-functions submissions, CAT is engineered as a coherent software system: all modules obey a shared UI contract, data flow conventions, and visual identity. This makes the platform predictable, navigable, and suitable for repeated engineering workflows.

The system name CAT reflects both functional scope—Computing, Algebra, Transform—and a terminal-friendly aesthetic represented through consistent ASCII-based visual elements.
This identity is not decorative; it is part of a broader user-experience strategy ensuring that transforms, matrices, and ASCII visualisation behave in a unified manner across the application.

Core Features
1. Matrix Computing Module

Matrix creation, printing, and basic operations

Determinant and orthogonality checks

CSV import/export for reproducible experiments

Error‐tolerant input system (no segmentation faults, no scanf desync)

Design considerations:

All prompts normalised to a predictable pattern

Clear success and failure messages

Layout stable under macOS and Linux terminals

2. Transform Module (Laplace & Fourier)

FFT with peak detection and noise estimation

CSV exports:

fourier_output.csv – magnitude/phase spectrum

peak_report.txt – ranked peak table

Real-time ASCII waveform preview (optional)

Laplace domain curve and plane sampling, output to .csv

Typical FFT output:

— FFT Summary —
Top Peaks:
   99.61 Hz | ████████████████████████
  100.59 Hz | █████████████████████
   98.63 Hz | ███████
  101.56 Hz | ████
   97.66 Hz | █

Dominant Frequency: 99.61 Hz

 /\_/\   FFT DONE!
( ^ᗜ^ )  Frequency Saved.
 > ^ <
Print ASCII waveform? (y/n):


Design considerations:

Unicode detection and fallback ensure compatibility on non-UTF-8 systems

All transforms produce deterministic text files for assessment reproducibility

ASCII plots sized to avoid wrapping in 80–100 column terminals

System Architecture

The project is structured into clearly separated, maintainable modules:

/Matrix
    matrix_ui.c
    matrix.c

/Transform
    transform_ui.c
    fourier_transform.c
    laplace_transform.c

ascii_ui.c
cat.c                ← Unified aesthetic layer
main.c               ← Global navigation

Architectural principles:

UI–Logic separation:
All computation is isolated from display logic.

Deterministic navigation:
Every submenu manages its own loop; interaction never “falls through”.

Uniform error handling using fgets + strtol.

Extensible file-writing pipeline: every numerical routine emits data in CSV for scientific reproducibility.

User-Centric Design

Although CAT is a CLI tool, significant attention was paid to user experience:

Consistency

Identical header layouts across modules

Cat ASCII markers provide location awareness

Clear sectioned outputs, especially for FFT summaries

Error-Resilience

No undefined behaviour under malformed input

No buffer overflows; no partial-read scanner states

Clarity

Visualisation prints are optional

Numerical results always exported for offline inspection

Menu state is always recoverable, even after deep submenu operations

CAT aims to function not merely as a program that “runs”, but as a complete computational instrument.

Build Instructions
Build with make:
```sh
make
./calculator
```

Testing

Testing verified that the system maintains structural stability during extended interactive sessions. Menu transitions, clear-screen cycles, Unicode elements, and algorithmic outputs remained consistent on multiple terminals. Transform exports, matrix routines, and ASCII previews behaved reliably and did not regress under repeated operations.

Project Status

This release establishes a complete, unified command-line computational engine ready for academic evaluation.
The CAT Engine integrates mathematical correctness, software engineering discipline, and a stable user experience into a cohesive final submission.

## Demonstration

The full demonstration shows my individual CAT Engine project.

[Watch the full individual project demonstration (4:07)](https://youtu.be/kuPptmUzMEE).
