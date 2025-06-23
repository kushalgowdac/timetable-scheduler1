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
