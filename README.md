# PF GUI Pixel Art Card

## Student

- Name: Asma Jamila
- Roll number: 260201009
- Section: CS-07 (B)

## About the program

This C++ program uses Raylib to draw a 24 by 24 moonlit cottage in a framed gallery card. The picture is stored as color numbers in a 2D integer array. The program scans that array to count each color, the non-background artwork pixels, and the number of colors used.

## Build and run on Windows with MSYS2 UCRT64

Install Raylib in the MSYS2 UCRT64 terminal if it is not already installed:

```sh
pacman -S mingw-w64-ucrt-x86_64-raylib
```

From this project folder, compile in PowerShell:

```powershell
& 'C:\msys64\ucrt64\bin\g++.exe' main.cpp -o pixel_gallery.exe -lraylib -lopengl32 -lgdi32 -lwinmm
```

Run the program:

```powershell
.\pixel_gallery.exe
```

Raylib is the GUI library. The artwork colors and shapes are set in `main.cpp`; customize them and make sure you can explain your changes before the viva.
