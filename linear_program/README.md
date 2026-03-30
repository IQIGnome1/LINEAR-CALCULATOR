# 🧮 LINEAR CALCULATOR

**Group members / Rühma liikmed:** Timur Kedrov, Denis Artemjev

---

## 📚 Project Description / Projekti kirjeldus

The goal of this project was to create a convenient calculator that, in addition to standard arithmetic operations (addition, subtraction, multiplication, division), can also solve **systems of linear equations** (2×2 and 3×3) as well as **quadratic equations**.

Our aim was to build a program that is comfortable, intuitive, and visually clean — something that could serve as a long-term **replacement for the standard desktop calculator**.

The program supports:
- Basic arithmetic calculations
- Expressions with `x`, `y`, `z` variables
- Solving systems of up to **three linear equations** (Cramer's Rule)
- Solving **quadratic equations**
- A convenient mouse-driven graphical interface
- A UI that feels like a mobile app

---

*Projekti eesmärk oli luua mugav kalkulaator, mis oskab lisaks tavapärastele matemaatika tehetele lahendada lineaarseid võrrandisüsteeme ja ruutvõrrandeid. Programm on mõeldud asendama tavalist arvutikalkulaatorit.*

---

## 🛠 Installation & Usage / Kasutamine ja kompileerimine

### ✅ Requirements / Eeldused

- **SFML 3.x** must be installed
- **C++20** compatible compiler
- **make** utility

---

### 🍎 macOS

```bash
brew install sfml
make
./bin/program
```

---

### 🐧 Linux

```bash
# Install SFML 3 (check your distro's package manager for sfml 3.x)
sudo apt install libsfml-dev

make
./bin/program
```

> ⚠️ Note: Many Linux distros still ship SFML 2 by default. This project requires **SFML 3**. If compilation fails, you may need to build SFML 3 from source: https://github.com/SFML/SFML

---

### 🪟 Windows

1. Install **MSYS2** from https://www.msys2.org/
2. Open the **MSYS2 MinGW x64** terminal and run:
```bash
pacman -S mingw-w64-x86_64-sfml
```
3. Add `C:\msys64\mingw64\bin` to your system PATH
4. Open the project folder in a terminal and run:
```bash
make
./bin/program.exe
```

> The font file `Share-Tech-CYR.otf` must be located in the same folder as the executable (`bin/`).

---

### 🧹 Clean build / Puhastamine

```bash
make clean
```

---

## 📁 Project Structure / Projekti struktuur

```
linear_program/
├── inc/               # Header files (.h)
├── src/               # Source files (.cpp)
├── bin/               # Compiled executable (created after make)
├── obj/               # Object files (created during build)
├── Share-Tech-CYR.otf # Font file
└── makefile
```

---

## ✨ Future Plans / Tulevikuplaanid

- Add an `Assets` folder for images and resources
- Add support for fractions and percentages
- Add `release` and `debug` build targets to the Makefile
- Package as a `.app` with a GUI icon for macOS

---

## 💬 Personal Feedback / Isiklik tagasiside

This project has been more than just a group assignment. It was great practice for working with a real desktop application:
- How to build a comfortable graphical user interface
- How to handle file paths across different environments
- How to make a program truly usable

---

*See projekt on olnud suurepärane treening reaalse töölauaäpiga töötamise jaoks: kuidas teha mugavat graafilist kasutajaliidest, kuidas käsitleda failiteid eri keskkondades, ja kuidas muuta programm tõeliselt kasutatavaks.*

---

## 📩 Contact / Võta ühendust

Timur Kedrov — kedrov@ut.ee
Denis Artemjev — denis.artemjev@ut.ee