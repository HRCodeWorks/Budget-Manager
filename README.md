# 💰 Budget Manager Pro

A desktop personal-finance application written in **C++** with a graphical interface built on **SFML**.

Budget Manager Pro helps you split your monthly income into spending categories and a savings goal, record expenses as you go, and see at a glance how much of each budget you have already used.

---

## Collaborators

* **Hiba Bhiri**
* **Roua Dridi**

---

## Features

* **First-launch setup:** Enter your name, first name, and monthly income.
* **Category-based budgeting:** Create categories (e.g. food, shops, home) and assign each a percentage of your available income. The app prevents the total (categories + savings) from exceeding 100%.
* **Savings management:** A default 10% savings rate, or a custom percentage of your choice.
* **Expense tracking:** Log an expense against any category.
* **Extra income:** Add additional income; category budgets are automatically recalculated according to their percentages.
* **Visual report:** One progress bar per category, colour-coded by consumption:

  * 🟢 **Green:** under 70%
  * 🟡 **Yellow:** 70% and above
  * 🟠 **Orange:** 90% and above
  * 🔴 **Red:** budget reached
* **Automatic persistence:** Data is saved to a local `data.txt` file and reloaded at the next launch.
* **Full reset:** Wipe all data and start over (with a confirmation screen).

---

## How the Budget Is Computed

```text
savings          = income × savings%
available income = income − savings
category budget  = available income × category%
remaining        = category budget − amount spent
```

### Example

With an income of **3500 DT** and **5% savings**:

* Savings = `3500 × 5% = 175 DT`
* Available income = `3500 − 175 = 3325 DT`
* Food category at **30%**:

  * Category budget = `3325 × 30% = 997.5 DT`

---

## Screens

| Screen           | Purpose                                     |
| ---------------- | ------------------------------------------- |
| **Setup**        | First-time configuration (name, income)     |
| **Main menu**    | Access to all actions                       |
| **Add expense**  | Record an expense in a category             |
| **Add income**   | Add extra income and rebalance budgets      |
| **New category** | Create a category with its percentage       |
| **Savings**      | Choose default or custom savings rate       |
| **Report**       | Progress bars, totals, and remaining budget |
| **Reset**        | Delete all data (confirmation required)     |

---

## Requirements

* A **C++ compiler with C++11 support** (MinGW / GCC recommended on Windows)
* **SFML 2.6.2**, with a GCC build matching your compiler version
* **Code::Blocks** *(optional — a `BudgetManager.cbp` project file is provided)*

### Fonts

The following fonts are used by the application:

* `FREESCPT.ttf` — Freestyle Script
* `FORTE.ttf` — Forte
* `BOD_B.ttf` — Bodoni MT Bold

> **Important! :** SFML binaries must match your compiler. A MinGW build of SFML only works with the same GCC version (and the same architecture: 32-bit vs 64-bit) used to compile your project.
>
> Mismatches are the most common cause of linking errors.

---

## SFML Configuration

### 1. Download SFML

Download the GCC package that matches your MinGW version from the official SFML download page and extract it somewhere convenient, for example:

```text
C:/SFML-2.6.2
```

The folder should contain:

```text
include/
lib/
bin/
```

---

### 2. Configure the Project in Code::Blocks

The provided `BudgetManager.cbp` contains absolute paths from the author's machine.

After opening the project, update them to match your installation.

#### a) Compiler Include Path

Go to:

**Project → Build options → Search directories → Compiler**

Add:

```text
C:/SFML-2.6.2/include
```

#### b) Linker Library Path

Go to:

**Project → Build options → Search directories → Linker**

Add:

```text
C:/SFML-2.6.2/lib
```

#### c) Linked Libraries

Go to:

**Project → Build options → Linker settings → Link libraries**

Use the following libraries:

| Target      | Libraries                                           |
| ----------- | --------------------------------------------------- |
| **Debug**   | `sfml-graphics-d`, `sfml-window-d`, `sfml-system-d` |
| **Release** | `sfml-graphics`, `sfml-window`, `sfml-system`       |

Remove any leftover entries pointing to another machine's paths, such as old `libsfml-*.a` files from a different SFML version.

---

### 3. Copy the DLLs Next to the Executable

SFML is linked dynamically, so the executable needs the runtime DLLs at launch.

Copy these files from:

```text
C:/SFML-2.6.2/bin
```

into:

```text
bin/Debug/
```

and/or:

```text
bin/Release/
```

#### Debug

```text
sfml-graphics-d-2.dll
sfml-window-d-2.dll
sfml-system-d-2.dll
```

#### Release

```text
sfml-graphics-2.dll
sfml-window-2.dll
sfml-system-2.dll
```

You may also need the MinGW runtime DLLs:

```text
libgcc_s_dw2-1.dll
libstdc++-6.dll
...
```

if you distribute the program to a machine without MinGW.

---

### 4. Fonts

The program looks for each font first in the working directory, then in:

```text
C:/Windows/Fonts/
```

If a font is missing, the program exits with:

```text
Erreur: Police non trouvee!
```

Either install the fonts on your system or copy the `.ttf` files next to the executable.

---

## Alternative: Build from the Command Line

```bash
g++ main.cpp -o BudgetManager \
    -I C:/SFML-2.6.2/include \
    -L C:/SFML-2.6.2/lib \
    -lsfml-graphics \
    -lsfml-window \
    -lsfml-system
```

Then copy the required DLLs and run:

```text
BudgetManager.exe
```

---

## Usage

1. Launch `BudgetManager.exe`.
2. On first launch, enter your name, first name, and monthly income.
3. Set your savings rate.
4. Create your categories. The total must stay ≤ 100%.
5. Add expenses as they occur.
6. Open **Afficher Rapport** to follow your consumption.
7. Use **Sauvegarder et Quitter** to exit.
8. Data is also saved after each action.

---

## Project Structure

```text
BudgetManager/
├── main.cpp             # Application source (UI, logic, persistence)
├── BudgetManager.cbp    # Code::Blocks project file
├── data.txt             # Generated at runtime: saved user data
└── README.md
```

---

## Data File Format

`data.txt` is a plain-text file generated automatically:

```text
<last name>
<first name>
<monthly income>
<savings %>
<savings amount>
<number of categories>
<category> <percentage> <max budget> <spent>
```

One line is used for each category.

> **Note:** Category names are stored space-separated, so use single-word names such as `food`, not `fast food`.

`data.txt` contains personal data. **Don't commit your own copy** (see `.gitignore`).

---

## Code Overview

* **`Categorie`** — Budget category (name, percentage, budget, spending, remaining amount, usage rate)
* **`Button`** — Clickable SFML button with hover effect
* **`InputBox`** — Text field with focus handling
* **`Screen` enum** — State machine driving the different screens
* **`saveData / loadData / resetData`** — File persistence

---

## Possible Improvements

* Expense history with dates and monthly statistics
* Charts (pie / bar) and CSV export
* Multi-currency support (currently displayed in DT, Tunisian dinar)
* Category names containing spaces
* Cross-platform build (CMake) and relative font/asset paths

---

## License & Academic Notice

This project was developed in an **academic context** as part of my studies.

It is not a professional product and is provided for **educational purposes only**.
