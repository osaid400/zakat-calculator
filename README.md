# Zakat Calculator (C Language)

A menu-driven console program written in C that calculates a person's yearly **Zakat**. The user enters gold, silver, cash, savings, business assets and debts. The program checks the **Nisab**, calculates **2.5% Zakat** when it is Farz, and saves every calculation in a file.

---

## Project Information

| Item | Details |
|------|---------|
| Course | Programming Fundamentals (Theory) |
| University | Sindh Madressatul Islam University (SMIU), Karachi |
| Language | C |
| Source file | `Zakat_Calculator.c` |
| Platform | Windows (uses `cls`, `color` and `pause` commands) |

---

## Features

- **Main menu** with six options: New Calculation, View Old Records, Search a Record, Delete a Record, Update Gold / Silver Rates, Exit
- **Built-in gold and silver rates** with the last update date shown at the top of the menu
- **Asset input:** gold (in tola), silver (in tola), cash in hand, savings in bank and business assets
- **Liabilities:** debts are subtracted from the total wealth before checking the Nisab
- **Nisab check** and **2.5% Zakat** calculation
- **Colored output:** aqua for menus, green when Zakat is Farz, red when wealth is below Nisab
- **Record keeping:** every calculation is saved in `zakat_record.txt` and can be viewed, searched by name or deleted
- **Rate update from inside the program:** new rates are saved in `rates.txt` and loaded on the next run
- **Input validation** for amounts, rates, date and menu choice

---

## Programming Concepts Used

| Concept | Where it is used |
|---------|------------------|
| Data variables | `float` for rates and amounts, `int` for choice and date, `char` arrays for name and month |
| Input / Output | `printf` and `scanf` for the menu, assets, debts and rates |
| If-else | Menu options, Nisab check, per-asset prompts, negative net wealth check |
| Loops | `do-while` for the menu and input validation; `for` to read and add assets; `while` to read the record file |
| Arrays | `amount[5]` stores the five asset values |
| Functions | A separate function for each task, such as `newCalculation()`, `searchRecord()` and `deleteRecord()` |
| File handling | `fopen`, `fprintf`, `fscanf`, `fclose`, `remove` and `rename` |

---

## How Zakat Is Calculated

1. **Gold value** = gold weight (tola) x gold rate per tola
2. **Silver value** = silver weight (tola) x silver rate per tola
3. **Total wealth** = gold + silver + cash + savings + business assets
4. **Net wealth** = total wealth - liabilities (never less than 0)
5. **Nisab** = 52.5 tola x silver rate per tola
6. If **net wealth >= Nisab**, then **Zakat = net wealth x 2.5%**
7. Otherwise Zakat is not Farz

> Zakat becomes Farz only after one complete lunar year on wealth that meets the Nisab. The program calculates the amount; confirming the year is the user's responsibility.

---

## Program Flow

```
Start
  |
  v
Load rates from rates.txt (if the file exists, otherwise use built-in rates)
  |
  v
+--> Show main menu with rates
|      |
|      +-- 1: Enter name, assets and debts -> calculate -> show summary -> save record
|      +-- 2: Display all records
|      +-- 3: Search records by name
|      +-- 4: Delete a record by number
|      +-- 5: Enter new rates and date -> save in rates.txt
|      +-- 6: Exit
|      |
+------+  (repeats until the user chooses 6)
```

---

## Files

| File | Purpose |
|------|---------|
| `Zakat_Calculator.c` | Complete source code |
| `rates.txt` | Created when rates are updated; stores gold rate, silver rate and date |
| `zakat_record.txt` | Created on the first calculation; stores one line per calculation |
| `images/` | Example output screenshots used in this README |

---

## How to Compile and Run

**Windows (GCC / MinGW), using the terminal in VS Code:**

```
gcc Zakat_Calculator.c -o Zakat_Calculator
.\Zakat_Calculator
```

**Dev C++ / Code::Blocks:** open `Zakat_Calculator.c`, then compile and run.

Notes:

- Run the program in a real terminal or console window. The Code Runner output panel in VS Code does not support `scanf` input, `cls` or `color`.
- `cls`, `color` and `pause` are Windows commands, so the screen clearing and colors work only on Windows.
- Enter the name as a single word (for example `Ahmed`).
- Gold and silver weights are entered in **tola** and the rates are **per tola**.

---

## Example Output

### 1. Main Menu

![Main Menu](images/01_main_menu.png)

### 2. New Calculation (Input Screen)

![New Calculation](images/02_new_calculation.png)

### 3. Result: Zakat is Farz (green screen)

![Zakat Farz](images/03_result_zakat_farz.png)

### 4. Result: Below Nisab (red screen)

![Below Nisab](images/04_result_below_nisab.png)

### 5. View Old Records

![Old Records](images/05_view_old_records.png)

### 6. Search a Record

![Search Record](images/06_search_record.png)

### 7. Delete a Record

![Delete Record](images/07_delete_record.png)

### 8. Update Gold / Silver Rates

![Update Rates](images/08_update_rates.png)

### 9. Invalid Menu Choice

![Invalid Choice](images/09_invalid_choice.png)

### 10. Exit

![Exit](images/10_exit.png)

---

## Sample Contents of the Data Files

**zakat_record.txt** (name, total, liabilities, net wealth, Nisab, Zakat)

```
Ahmed 1363035.00 50000.00 1313035.00 246067.50 32825.88
Sara 55000.00 5000.00 50000.00 246067.50 0.00
```

**rates.txt** (gold rate, silver rate, date)

```
400500.000000 4720.000000 10 Dec 2026
```

---

## Limitations

- The gold and silver rates are not fetched automatically. They must be updated manually from the menu.
- Names must be a single word.
- Screen clearing and colors work only on Windows.
- The program uses the silver Nisab (52.5 tola) only.

## Possible Future Improvements

- Support both gold and silver Nisab
- Add more asset types such as prize bonds and investments
- Add password protection for the records

## Author

- Muhammad Abdullah Farooq