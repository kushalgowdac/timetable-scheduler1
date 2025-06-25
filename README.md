<<<<<<< HEAD
First run timetable_scheduler_greedy.cpp, it will generate timetable.json ,thereafter run the tkinter_ui_greedy to get the ui
tkinter_ui_greedy_allSemTT shows all sem tt together

<!-- use g++ not gcc to compile cpp programs -->

timetable_scheduler/
├── timetable_scheduler.cpp  # C++ code for greedy algorithm
├── timetable_ui.py          # Tkinter UI
├── datasets/                # Folder for dataset CSV files
│   ├── dataset1.csv         # Original dataset
│   ├── dataset1_config.csv  # Original dataset with room details
│   ├── dataset2.csv          # Smaller dataset
│   └── dataset2_config.csv   # Smaller dataset with room details
├── timetable.json           # Output from C++ (generated)

- Use the CSV format: name,semester,credits,type,teacher,hours_needed.
- Ensure lab rooms include “Lab” in name for isValidSlot check.
    
    Example for larger dataset (20 subjects):
    
    Calculus,Sem1,3,Theory,T1,3
    Mechanics,Sem1,3,Theory,T2,3
    ...
    BigData,Sem4,4,Lab,T6,4
    

- **Details**: 15 subjects, 3 semesters (Sem1, Sem3, Sem5), 8 teachers (T1–T8), 5 rooms (Classroom1–3, Lab1–2).
- **Hours**: 45 total (15×3 for Sem1, 15×3 for Sem3, 5×4 for Sem5).

dataset2:

- **Details**: 9 subjects, 2 semesters (Sem1, Sem2), 5 teachers (T1–T5), 3 rooms (Classroom1–2, Lab1).
- **Hours**: 27 total (9×3 for Sem1, 6×3 + 3×4 for Sem2).

- Compile/run C++ with dataset:
    
    g++ .\timetable_scheduler_greedy.cpp -o scheduler
    
    .\scheduler .\datasets\dataset1.csv .\datasets\dataset1_config.csv
    
- Run UI: python timetable_ui.py.
=======
# 📅 Timetable Scheduler

A full-stack web application that provides a user-friendly interface for generating academic timetables using a C++ backend engine. Built with a modern tech stack (React + TypeScript + Node.js), it features file uploads, interactive UI, real-time status, and downloadable outputs.

---

## 🚀 Features

- 🗂 **File Upload Interface** – Upload `dataset.csv` and `config.csv` to generate a schedule
- 🔄 **Real-time Processing** – View live status while the scheduler runs
- 🧾 **Interactive Timetable Grid** – Color-coded, filterable display of final schedule
- 📤 **Download Output** – Export your schedule as CSV
- 📱 **Responsive UI** – Works great on both desktop and mobile
- 🧪 **Sample Data** – Preloaded example files to test quickly

---

## 🛠 Tech Stack

| Layer       | Tech                            |
|-------------|---------------------------------|
| Frontend    | React + TypeScript + Vite       |
| UI Library  | Tailwind CSS + ShadCN Components|
| Backend     | Node.js + Express + tsx         |
| Scheduler   | C++ Program (compiled)          |
| Tooling     | Git, NPM, Replit/Vercel-ready   |

---

## 📦 Getting Started

### ✅ Prerequisites

- Node.js (v18 or higher)
- GCC/G++ compiler (for the C++ scheduler)
- Git

### ⚙️ Installation & Running

```bash
# 1. Clone the repository
git clone https://github.com/kushalgowdac/timetable-scheduler.git
cd timetable-scheduler

# 2. Install dependencies
npm install

# 3. Start the development server
npm run dev

The app will be available at http://localhost:5000
Make sure scheduler.exe (C++ binary) is present in the root
>>>>>>> harshith
