#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
#include <fstream>

// Struct for a subject with details
struct Subject {
    std::string name;      // Subject name (e.g., Math)
    std::string semester;  // Semester (e.g., Sem1)
    int credits;           // Credits (e.g., 3 or 4)
    std::string type;      // Type: "Theory" or "Lab"
    std::string teacher;   // Teacher (e.g., T1)
    int hours_needed;      // Hours per week (e.g., 3 for theory, 4 for lab)
};

// Struct for a timetable slot
struct Slot {
    int day;               // 0 = Monday, ..., 4 = Friday
    int time;              // 0 = 9AM, ..., 5 = 2PM
    std::string room;      // Room (e.g., Classroom1, Lab1)
    std::string subject;   // Assigned subject
    std::string teacher;   // Assigned teacher
    std::string semester;  // Assigned semester
};

// Check if a slot is valid (no conflicts for teacher, semester, or room)
bool isValidSlot(const Subject& sub, const Slot& slot, const std::vector<Slot>& timetable) {
    for (const auto& assigned : timetable) {
        if (assigned.day == slot.day && assigned.time == slot.time) {
            if (assigned.teacher == sub.teacher) return false; // Teacher conflict
            if (assigned.semester == sub.semester) return false; // Semester conflict
            if (assigned.room == slot.room) return false; // Room conflict
        }
    }
    // Labs must be in lab rooms
    if (sub.type == "Lab" && (slot.room != "Lab1" && slot.room != "Lab2")) return false;
    return true;
}

// Greedy algorithm to schedule timetable
std::vector<Slot> scheduleTimetable(std::vector<Subject>& subjects) {
    std::vector<Slot> timetable;
    std::vector<std::string> rooms = {"Classroom1", "Classroom2", "Classroom3", "Lab1", "Lab2"};
    std::vector<std::string> days = {"Monday", "Tuesday", "Wednesday", "Thursday", "Friday"};
    std::vector<std::string> times = {"9AM", "10AM", "11AM", "12PM", "1PM", "2PM"};

    // Sort subjects: labs first, then by credits
    std::sort(subjects.begin(), subjects.end(), [](const Subject& a, const Subject& b) {
        if (a.type == "Lab" && b.type != "Lab") return true;
        if (a.type != "Lab" && b.type == "Lab") return false;
        return a.credits > b.credits;
    });

    // Assign each subject to valid slots
    for (auto& sub : subjects) {
        int hours_assigned = 0;
        for (int day = 0; day < 5 && hours_assigned < sub.hours_needed; ++day) {
            for (int time = 0; time < 6 && hours_assigned < sub.hours_needed; ++time) {
                for (const auto& room : rooms) {
                    Slot slot = {day, time, room, sub.name, sub.teacher, sub.semester};
                    if (isValidSlot(sub, slot, timetable)) {
                        timetable.push_back(slot);
                        ++hours_assigned;
                        // For labs, assign 2-hour blocks in consecutive slots
                        if (sub.type == "Lab" && hours_assigned < sub.hours_needed) {
                            Slot next_slot = {day, time + 1, room, sub.name, sub.teacher, sub.semester};
                            if (time + 1 < 6 && isValidSlot(sub, next_slot, timetable)) {
                                timetable.push_back(next_slot);
                                ++hours_assigned;
                            }
                        }
                    }
                }
            }
        }
    }

    return timetable;
}

// Convert timetable to JSON-like string
std::string timetableToJson(const std::vector<Slot>& timetable) {
    std::vector<std::string> days = {"Monday", "Tuesday", "Wednesday", "Thursday", "Friday"};
    std::vector<std::string> times = {"9AM", "10AM", "11AM", "12PM", "1PM", "2PM"};
    std::string json = "[\n";
    for (size_t i = 0; i < timetable.size(); ++i) {
        json += "  {\"day\": \"" + days[timetable[i].day] + "\", ";
        json += "\"time\": \"" + times[timetable[i].time] + "\", ";
        json += "\"room\": \"" + timetable[i].room + "\", ";
        json += "\"subject\": \"" + timetable[i].subject + "\", ";
        json += "\"teacher\": \"" + timetable[i].teacher + "\", ";
        json += "\"semester\": \"" + timetable[i].semester + "\"}";
        if (i < timetable.size() - 1) json += ",";
        json += "\n";
    }
    json += "]";
    return json;
}

int main() {
    // Sample dataset: 15 subjects across 3 semesters
    std::vector<Subject> subjects = {
        {"Math", "Sem1", 3, "Theory", "T1", 3},
        {"Physics", "Sem1", 3, "Theory", "T2", 3},
        {"Chemistry", "Sem1", 3, "Theory", "T3", 3},
        {"English", "Sem1", 3, "Theory", "T4", 3},
        {"CS101", "Sem1", 3, "Theory", "T5", 3},
        {"Algorithms", "Sem3", 3, "Theory", "T1", 3},
        {"DataStruct", "Sem3", 3, "Theory", "T6", 3},
        {"DBMS", "Sem3", 3, "Theory", "T7", 3},
        {"OS", "Sem3", 3, "Theory", "T8", 3},
        {"Networks", "Sem3", 3, "Theory", "T5", 3},
        {"AI", "Sem5", 4, "Lab", "T2", 4},
        {"ML", "Sem5", 4, "Lab", "T6", 4},
        {"Compilers", "Sem5", 4, "Lab", "T7", 4},
        {"Graphics", "Sem5", 4, "Lab", "T3", 4},
        {"IoT", "Sem5", 4, "Lab", "T4", 4}
    };

    // Generate timetable
    std::vector<Slot> timetable = scheduleTimetable(subjects);

    // Save to file
    std::ofstream out("timetable.json");
    if (!out.is_open()) {
        std::cerr << "Error: Could not open timetable.json for writing\n";
        return 1;
    }
    out << timetableToJson(timetable);
    out.close();

    std::cout << "Timetable generated and saved to timetable.json\n";
    return 0;
}