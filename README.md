# 🎓 College Scholarship Eligibility and Distribution System

A console-based **College Scholarship Eligibility and Distribution System** developed using **C++ and Object-Oriented Programming (OOP)** concepts.

This project evaluates student eligibility and distributes scholarships based on academic performance, family income, and sports achievements.

## 🚀 Features

- Add student academic and personal details.
- Check Merit Scholarship eligibility.
- Check Need-Based Scholarship eligibility.
- Check Sports Scholarship eligibility.
- Rank eligible candidates based on scores.
- Allocate scholarships according to available funds.
- Handle invalid records using exception handling.
- Generate and save an allocation report in a text file.

## 🛠️ Technologies Used

- **Language:** C++
- **IDE:** Visual Studio Code
- **Compiler:** GCC (G++)
- **Application Type:** Console-Based

## 📚 OOP Concepts Used

1. **Classes and Objects** – To manage student and scholarship information.
2. **Inheritance** – To create different scholarship classes from a base class.
3. **Polymorphism** – To implement different scholarship eligibility rules.
4. **Virtual Functions** – To define common scholarship operations.
5. **Function Overriding** – To customize scholarship calculations.
6. **Exception Handling** – To handle invalid input and records.
7. **File Handling** – To save scholarship allocation reports.
8. **Constant Members** – To maintain the total scholarship fund.

## 📂 Project Structure

```text
College-Scholarship-Management-System/
│
├── main.cpp
├── allocation_report.txt
└── README.md
```

## ⚙️ How to Run

**Step 1:** Clone the repository.

```bash
git clone YOUR_REPOSITORY_URL
```

**Step 2:** Open the project folder.

```bash
cd College-Scholarship-Management-System
```

**Step 3:** Compile the program.

```bash
g++ main.cpp -o scholarship
```

**Step 4:** Run the program.

```bash
./scholarship
```

For Windows:

```bash
.\scholar
