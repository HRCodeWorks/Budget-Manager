**💰 Budget Manager Pro**

A desktop personal-finance application written in C++ with a graphical interface built on SFML. Budget Manager Pro helps you split your monthly income into spending categories and a savings goal, record expenses as you go, and see at a glance how much of each budget you have already used.

**Collaborators**
  Hiba bhiri
  Roua Dridi
  
**✨ Features**
First-launch setup: enter your name, first name and monthly income.
Category-based budgeting: create categories (e.g. food, shops, home) and assign each a percentage of your available income. The app prevents the total (categories + savings) from exceeding 100 %.
Savings management: a default 10 % savings rate, or a custom percentage of your choice.
Expense tracking: log an expense against any category.
Extra income: add additional income; category budgets are automatically recalculated according to their percentages.
Visual report: one progress bar per category, colour-coded by consumption:
  🟢 green: under 70 %
  🟡 yellow: 70 % and above
  🟠 orange: 90 % and above
  🔴 red: budget reached
Automatic persistence: data is saved to a local data.txt file and reloaded at the next launch.
Full reset: wipe all data and start over (with a confirmation screen).

**🧮 How the budget is computed**
savings            = income × savings%
available income   = income − savings
category budget    = available income × category%
remaining          = category budget − amount spent

Example: with an income of 3500 DT and 5 % savings (175 DT), the available income is 3325 DT. A food category at 30 % receives a budget of 997.5 DT.

**🖥️ Screens**

**Screen**	                    **Purpose**
Setup	                  First-time configuration (name, income)
Main menu	              Access to all actions
Add expense	            Record an expense in a category
Add income	            Add extra income and rebalance budgets
New category	          Create a category with its percentage
Savings	                Choose default or custom savings rate
Report	                Progress bars, totals and remaining budget
Reset	                  Delete all data (confirmation required)

**🛠️ Requirements**
A C++ compiler with C++11 support (MinGW / GCC recommended on Windows)
SFML 2.6.2, GCC build matching your compiler version
Code::Blocks (optional, a project file BudgetManager.cbp is provided)
The following fonts (shipped with Windows/Microsoft Office):
FREESCPT.ttf (Freestyle Script)
FORTE.ttf (Forte)
BOD_B.ttf (Bodoni MT Bold)

⚠️ Important: SFML binaries must match your compiler. A MinGW build of SFML only works with the same GCC version (and the same architecture: 32-bit vs 64-bit) used to compile your project. Mismatches are the most common cause of linking errors.

**⚙️ SFML Configuration**
1. Download SFML

Download the GCC package that matches your MinGW version from the official SFML download page and extract it somewhere convenient, for example:

C:/SFML-2.6.2

The folder should contain include/, lib/ and bin/.

2. Configure the project in Code::Blocks

The provided BudgetManager.cbp contains absolute paths from the author's machine. After opening the project, update them to match your installation.

a) Compiler include path Project → Build options → Search directories → Compiler → add:

C:/SFML-2.6.2/include

b) Linker library path Project → Build options → Search directories → Linker → add:

C:/SFML-2.6.2/lib

c) Linked libraries Project → Build options → Linker settings → Link libraries, in this order:

Target	Libraries
Debug	sfml-graphics-d, sfml-window-d, sfml-system-d
Release	sfml-graphics, sfml-window, sfml-system

Remove any leftover entries pointing to another machine's paths (e.g. old libsfml-*.a files from a different SFML version).

3. Copy the DLLs next to the executable

SFML is linked dynamically, so the executable needs the runtime DLLs at launch. Copy these from C:/SFML-2.6.2/bin into bin/Debug/ (and/or bin/Release/):

Debug: sfml-graphics-d-2.dll, sfml-window-d-2.dll, sfml-system-d-2.dll
Release: sfml-graphics-2.dll, sfml-window-2.dll, sfml-system-2.dll

You may also need the MinGW runtime DLLs (libgcc_s_dw2-1.dll, libstdc++-6.dll, …) if you distribute the program to a machine without MinGW.

4. Fonts

The program looks for each font first in the working directory, then in C:/Windows/Fonts/. If a font is missing, it exits with "Erreur: Police non trouvee!". Either install the fonts on your system or copy the .ttf files next to the executable.

Alternative: build from the command line
bash
g++ main.cpp -o BudgetManager \
    -I C:/SFML-2.6.2/include \
    -L C:/SFML-2.6.2/lib \
    -lsfml-graphics -lsfml-window -lsfml-system

Then copy the DLLs and run BudgetManager.exe.
**▶️ Usage**
Launch BudgetManager.exe.
On first launch, enter your name, first name and monthly income.
Set your savings rate, then create your categories (the total must stay ≤ 100 %).
Add expenses as they occur and open Afficher Rapport to follow your consumption.
Use Sauvegarder et Quitter to exit; data is also saved after each action.
📁 Project structure
BudgetManager/
├── main.cpp             # Application source (UI, logic, persistence)
├── BudgetManager.cbp    # Code::Blocks project file
├── data.txt             # Generated at runtime: saved user data
└── README.md
💾 Data file format

data.txt is plain text, generated automatically:

<last name>
<first name>
<monthly income>
<savings %>
<savings amount>
<number of categories>
<category> <percentage> <max budget> <spent>     (one line per category)

Note: category names are stored space-separated, so use single-word names (e.g. food, not fast food). data.txt contains personal data: don't commit your own copy (see .gitignore).

**🧱 Code overview**
Categorie: budget category (name, percentage, budget, spending, remaining amount, usage rate)
Button: clickable SFML button with hover effect
InputBox: text field with focus handling
Screen enum: state machine driving the different screens
saveData / loadData / resetData: file persistence
🚀 Possible improvements
Expense history with dates and monthly statistics
Charts (pie / bar) and CSV export
Multi-currency support (currently displayed in DT, Tunisian dinar)
Category names containing spaces
Cross-platform build (CMake) and relative font/asset paths

**📄 License & Academic Notice**
This project was developed in an academic context as part of my studies. It is not a professional product: it is provided for educational purposes only.
