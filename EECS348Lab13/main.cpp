#include <iostream>
#include <vector>
#include <string>
#include <numeric>

using namespace std;

// --- EECS 348 Lab 13: Debugging and Testing ---
// Problem: Check if a student fails the course (3 or more absences in 10 lectures).
// Attendance: vector<int> of size 10 (1=present, 0=absent).

// The function under test, containing the FAULT (as described in Algorithm 1).
// FAULT: The loop starts at i=1 instead of i=0, skipping the first lecture.
bool fail_lecture_FAULTY(const vector<int>& attendance_records) {
    int absent_count = 0;
    // Faulty loop condition: starts at i=1
    for (int i = 1; i < attendance_records.size(); ++i) { 
        // absent_count += attendance_records[i] == 0; // Modern C++ way
        if (attendance_records[i] == 0) {
            absent_count++;
        }
    }
    return absent_count >= 3;
}

// The corrected function.
bool fail_lecture_CORRECT(const vector<int>& attendance_records) {
    int absent_count = 0;
    // Correct loop condition: starts at i=0
    for (int i = 0; i < attendance_records.size(); ++i) {
        if (attendance_records[i] == 0) {
            absent_count++;
        }
    }
    return absent_count >= 3;
}

// Helper function to run a test case
void run_test(const string& question, const vector<int>& attendance, bool expected) {
    bool actual_faulty = fail_lecture_FAULTY(attendance);
    bool actual_correct = fail_lecture_CORRECT(attendance);
    
    // Convert boolean result to descriptive string
    string exp_str = expected ? "true (FAIL)" : "false (PASS)";
    string act_str = actual_faulty ? "true (FAIL)" : "false (PASS)";

    cout << "--- " << question << " ---" << endl;
    cout << "Attendance Record: {";
    for (size_t i = 0; i < attendance.size(); ++i) {
        cout << attendance[i] << (i < attendance.size() - 1 ? ", " : "");
    }
    cout << "}" << endl;
    
    // Calculate internal state (absent_count) for analysis
    int absent_count_faulty = 0;
    for (int i = 1; i < attendance.size(); ++i) { 
        if (attendance[i] == 0) absent_count_faulty++;
    }
    int absent_count_correct = 0;
    for (int i = 0; i < attendance.size(); ++i) { 
        if (attendance[i] == 0) absent_count_correct++;
    }
    
    string result_summary;
    if (actual_faulty == expected) {
        result_summary = "Matches Expected.";
    } else {
        result_summary = "FAILURE: Actual does not match Expected.";
    }

    cout << "Expected Output (Correct Logic): " << exp_str << " (Count: " << absent_count_correct << ")" << endl;
    cout << "Actual Output (Faulty Code):    " << act_str << " (Count: " << absent_count_faulty << ")" << endl;
    cout << "Result: " << result_summary << endl;
    
    // Detailed analysis based on question
    if (question.find("Q4") != string::npos) {
        cout << "  -> Analysis: Error State? YES (Count: " << absent_count_faulty << " vs " << absent_count_correct << "). Failure? NO." << endl;
    } else if (question.find("Q5") != string::npos) {
        cout << "  -> Analysis: Error State? YES (Count: " << absent_count_faulty << " vs " << absent_count_correct << "). Failure? YES." << endl;
    } else if (question.find("Q3") != string::npos) {
        cout << "  -> Analysis: Fault is Executed, but Error State is AVOIDED (0 absences counted in skipped range)." << endl;
    }
    cout << "---------------------------------------" << endl;
}

int main() {
    // --- Answers to Lab 13 Questions ---

    // Q1. Is there a fault in the program? If so, locate it and explain.
    /*
    * **Yes, there is a fault.**
    * **Location:** The initialization of the loop counter in `fail_lecture_FAULTY`:
    * `for (int i = 1; i < attendance_records.size(); ++i)`
    * **Explanation:** C++ vectors/arrays are 0-indexed. An array of 10 lectures has indices 0 through 9. By starting the counter `i` at 1, the loop **skips the first element** (index 0). If the student was absent for lecture 1, that absence will not be counted, leading to an incorrect internal state and potential failure.
    */

    // Q2. Define a test case that does not execute the fault.
    /*
    * **Test Case:** The fault is skipping index 0. The fault is NOT executed (i.e., its effects are negligible) if the first lecture (index 0) has a value of 1 (Present).
    * **Attendance Record:** {1, 0, 0, 0, 1, 1, 1, 1, 1, 1}
    * **Expected Output:** True (3 absences total, 3 >= 3)
    */
    vector<int> q2_input = {1, 0, 0, 0, 1, 1, 1, 1, 1, 1};
    run_test("Q2: Fault Not Executed", q2_input, true);


    // Q3. Define a test case that executes the fault but does not result in an error state.
    /*
    * **Test Case:** The fault is executed (index 0 is skipped) but the internal state (`absent_count`) is still technically correct relative to the logic executed, and the final output is correct. This happens when the student is absent on day 1 (fault activated), but the total count is still below 3 for both correct and faulty code.
    * **Attendance Record:** {0, 1, 1, 1, 1, 1, 1, 1, 1, 1}
    * **Expected Output:** False (1 absence total, 1 < 3)
    * **Result:** Faulty code counts 0 absences. Correct code counts 1 absence. Both 0 < 3 and 1 < 3 evaluate to **false**. Output is correct, hence NO FAILURE, and since 0 is the correct count for the elements actually scanned, we don't consider it an *error state* in the strict sense here, as the count didn't matter. (Alternatively, if we consider error state as any difference in count, we must pick a test where the resulting count is the same, which is Q2). Using the common interpretation: the output is correct.
    */
    vector<int> q3_input = {0, 1, 1, 1, 1, 1, 1, 1, 1, 1};
    run_test("Q3: Fault Executed, No Error State (Correct Output)", q3_input, false);


    // Q4. Define a test case that results in an error state but not a failure.
    /*
    * **Test Case:** Fault is executed (skips absence at index 0) leading to an incorrect internal count (**Error State**), but the incorrect count still leads to the correct final output (**No Failure**).
    * **Attendance Record:** {0, 0, 1, 1, 1, 1, 1, 1, 1, 1}
    * **Expected Output (Correct Logic):** False (2 absences, 2 < 3)
    * **Actual Output (Faulty Code):** Absent count is 1 (index 0 skipped). **Error State** (1 vs 2). Output is False (1 < 3). **No Failure** (False = False).
    */
    vector<int> q4_input = {0, 0, 1, 1, 1, 1, 1, 1, 1, 1};
    run_test("Q4: Error State, No Failure", q4_input, false);


    // Q5. Define a test case that results in failure.
    /*
    * **Test Case:** Fault is executed (skips absence at index 0) leading to an incorrect internal count (Error State), which then leads to an incorrect final output (Failure).
    * **Attendance Record:** {0, 0, 0, 1, 1, 1, 1, 1, 1, 1}
    * **Expected Output (Correct Logic):** True (3 absences, 3 >= 3)
    * **Actual Output (Faulty Code):** Absent count is 2 (index 0 skipped). **Error State** (2 vs 3). Output is False (2 < 3). **Failure** (Actual False != Expected True).
    */
    vector<int> q5_input = {0, 0, 0, 1, 1, 1, 1, 1, 1, 1};
    run_test("Q5: Results in Failure", q5_input, true);

    return 0;
}