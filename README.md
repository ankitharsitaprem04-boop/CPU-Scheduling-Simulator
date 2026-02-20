# CPU Scheduling Simulator (C++)

A menu-driven C++ application that simulates fundamental CPU scheduling algorithms used in Operating Systems.  
The project demonstrates how different scheduling techniques impact process execution order, waiting time, and turnaround time.

---

## 🚀 Implemented Algorithms

- First Come First Serve (FCFS)
- Shortest Job First (SJF) – Non-Preemptive
- Priority Scheduling – Non-Preemptive
- Round Robin Scheduling

---

## 📌 Features

- Accepts user input for:
  - Arrival Time
  - Burst Time
  - Priority
- Calculates:
  - Waiting Time (WT)
  - Turnaround Time (TAT)
  - Average Waiting Time
  - Average Turnaround Time
- Menu-driven interface
- Uses C++ STL (vector, sort)

---

## 🧮 Formulas Used

- Turnaround Time (TAT) = Completion Time – Arrival Time  
- Waiting Time (WT) = Turnaround Time – Burst Time  

---

## 🛠 Technologies Used

- C++
- Standard Template Library (STL)
- VS Code

---

## ▶️ How to Run

### Compile

```bash
g++ main.cpp -o cpu
```

### Run

Windows:
```bash
cpu
```

Mac/Linux:
```bash
./cpu
```

---

## 🎯 Learning Outcomes

- Strengthened understanding of CPU scheduling concepts
- Analyzed performance trade-offs between algorithms
- Improved C++ implementation skills

---

## 👨‍💻 Author

Ankit Kumar  
B.Tech CSE Student
