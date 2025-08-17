// Student Name: Jane Smith
// Student Number: 98765432
// Purpose: Perform inorder traversal to print patient IDs in sorted order with XAI comments

#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>
#include <stack>

/*
 * Patient
 * -------
 * Purpose:
 * - Represents a single patient record in the hospital system.
 * - Stores essential patient information required for tracking, sorting, and searching.
 *
 * Fields:
 * 1) int patientID
 *    - Unique integer identifier for each patient.
 *    - Used as a key in data structures like Binary Search Trees (BST) or maps.
 *
 * 2) std::string name
 *    - Stores the patient's first/given name.
 *    - Important for display and record matching.
 *
 * 3) std::string surname
 *    - Stores the patient's family/last name.
 *    - Can be used for sorting, searching, or display purposes.
 *
 * 4) std::string lastVisited
 *    - Stores the date of the last visit as a string in format YYYY-MM-DD.
 *    - Enables tracking patient visit history and scheduling.
 *
 * XAI Notes:
 * - Using separate fields rather than a single string allows easier sorting,
 *   searching, and data validation.
 * - patientID is intended as a **unique key**, ideal for data structures like BSTs,
 *   hash maps, or databases.
 * - lastVisited is kept as a string for simplicity, but could be converted to a
 *   date type for comparisons or analytics.
 */
struct Patient {
    int patientID;
    std::string name;
    std::string surname;
    std::string lastVisited;
};


// Goal: Print all patient IDs from a Binary Search Tree (BST) in ascending order
// using an inorder traversal. Includes detailed XAI-style comments.
struct Node {
    int key;
    Node* left;
    Node* right;

    explicit Node(int k) : key(k), left(nullptr), right(nullptr) {}
};

Node* insertPatientID(Node* root, int patientID);
void inorderPrintIterative(Node* root);
void readPatientsFromFile(std::vector<Patient>& patients);

int main() {
    /*
     * Step 1: Prepare a container for patient records
     * -----------------------------------------------
     * std::vector<Patient> patients;
     * - We use a vector to store all patient records read from the file.
     * - Vectors are dynamic arrays, so we can easily push_back new patients.
     */
    std::vector<Patient> patients;

    /*
     * Step 2: Read patients from file
     * --------------------------------
     * readPatientsFromFile(patients);
     * - Populates the 'patients' vector by reading from "patient_list.txt".
     * - Each line in the file becomes a Patient struct.
     * - Ensures we have all patient IDs ready for BST insertion.
     */
    readPatientsFromFile(patients);

    /*
     * Step 3: Initialize an empty Binary Search Tree (BST)
     * ----------------------------------------------------
     * Node* root = nullptr;
     * - root will eventually point to the top node of the BST.
     * - Initially nullptr indicates an empty tree.
     */
    Node* root = nullptr;

    /*
     * Step 4: Insert patient IDs into the BST
     * ----------------------------------------
     * for (const auto& patient : patients) {
     *     root = insertPatientID(root, patient.patientID);
     * }
     * - Iterates through each patient in the vector.
     * - Inserts patient.patientID into the BST using the insertPatientID function.
     * - BST ensures efficient searching and ordered storage of patient IDs.
     * - The root may change only if the tree was initially empty.
     */
    for (const auto& patient : patients) {
        root = insertPatientID(root, patient.patientID);
    }

    /*
     * Step 5: Print all patient IDs in ascending order
     * -------------------------------------------------
     * inorderPrintIterative(root);
     * - Performs an inorder traversal of the BST.
     * - In a BST, inorder traversal visits nodes in ascending order of keys.
     * - Prints patient IDs in sorted order to the console.
     */
    inorderPrintIterative(root);

    /*
     * Step 6: Exit program
     * --------------------
     * return 0;
     * - Indicates successful execution.
     */
    return 0;
}

/*
 * insertPatientID
 * ----------------
 * Inserts a patient ID into a Binary Search Tree (BST) and returns
 * the (possibly new) root pointer.
 *
 * Explainable AI (XAI) notes embedded step-by-step:
 * 1) If the tree is empty (root == nullptr), the new node becomes the root.
 * 2) Otherwise, walk down the tree:
 *      - If id < current->key, go left (all smaller keys live on the left).
 *      - If id > current->key, go right (all larger keys live on the right).
 *      - If id == current->key, we choose to **ignore duplicates** to preserve
 *        the BST property (alternative policies could count or store a list).
 * 3) When we find a null child where the key should live, attach a new node there.
 * 4) Return the original root (unless the tree was empty at the start).
 *
 * Correctness intuition:
 *  - Every move preserves the BST invariant: all keys in a node's left subtree
 *    remain < node->key and all in the right subtree remain > node->key.
 *  - We only create one new node and place it at the first position where the path
 *    dictates (unique by BST rules), so the structure remains a valid BST.
 *
 * Complexity:
 *  - Time: O(h), where h is the tree height (O(log n) on average, O(n) worst-case).
 *  - Space: O(1) auxiliary (iterative; no recursion stack).
 */
Node* insertPatientID(Node* root, int patientID) {
    // Case 1: empty tree → new node becomes the root.
    if (root == nullptr) {
        return new Node(patientID);
    }

    Node* current = root;   // Cursor we move down the tree.
    Node* parent  = nullptr; // Tracks the node above 'current' to attach new child.

    // Step through the tree until we find the correct null slot.
    while (current != nullptr) {
        parent = current; // Keep track of the last non-null node visited.

        if (patientID < current->key) {
            // Go left: target key is smaller than current key.
            current = current->left;
        } else if (patientID > current->key) {
            // Go right: target key is larger than current key.
            current = current->right;
        } else {
            // patientID == current->key → duplicate policy: ignore insert.
            // Returning the unchanged root preserves structure and invariant.
            return root;
        }
    }

    // 'parent' is the node under which we must attach the new node.
    if (patientID < parent->key) {
        parent->left = new Node(patientID);
    } else {
        parent->right = new Node(patientID);
    }

    // Root never changes for non-empty trees in this iterative insertion.
    return root;
}

/*
 * inorderPrintIterative (non-recursive variant)
 * ---------------------------------------------
 * Same LEFT → NODE → RIGHT visitation order, but implemented with an explicit stack.
 *
 * XAI steps:
 * - We simulate the call stack:
 *   * Drill down left, pushing nodes as we go (deferring their "visit").
 *   * When we hit null, pop the most recent node (the leftmost not-yet-visited),
 *     visit it, then move to its right subtree.
 *
 * Why useful:
 * - Avoids deep recursion on skewed trees (prevents stack overflow in worst-case).
 *
 * Complexity:
 * - Time:  O(n)
 * - Space: O(h) for the explicit stack.
 */
void inorderPrintIterative(Node* root) {
    std::stack<Node*> st;
    Node* curr = root;

    // Loop continues while there are nodes to process either in the stack or via curr.
    while (curr != nullptr || !st.empty()) {
        // 1) Push all left descendants to reach the smallest element available.
        while (curr != nullptr) {
            st.push(curr);
            curr = curr->left; // move left (toward smaller keys)
        }

        // 2) The top of the stack is the next smallest unvisited node.
        curr = st.top();
        st.pop();

        // "Visit" it: print patientID in sorted sequence.
        std::cout << curr->key << "\n";

        // 3) Now explore the right subtree of the visited node (larger keys).
        curr = curr->right;
    }
}

/*
 * readPatientsFromFile
 * --------------------
 * Purpose:
 * - Reads patient records from a CSV text file "patient_list.txt".
 * - Stores each patient in a vector of Patient structs.
 *
 * XAI Explanation:
 * 1) std::ifstream file("patient_list.txt");
 *      - Opens the file for reading.
 *      - If the file does not exist or cannot be opened, we detect this immediately.
 *
 * 2) if (!file.is_open()) { ... }
 *      - Safety check: prevents program from crashing if file cannot be opened.
 *      - Provides informative error output to console.
 *
 * 3) std::getline(file, line);
 *      - Reads the first line, which is the header (column names).
 *      - We skip this because it does not contain actual patient data.
 *
 * 4) while (std::getline(file, line)) { ... }
 *      - Iterates through each remaining line in the file.
 *      - Each line represents one patient's record.
 *
 * 5) std::stringstream ss(line);
 *      - Creates a string stream from the current line.
 *      - Allows splitting the line into individual values based on a delimiter.
 *
 * 6) std::getline(ss, patientID, ',');
 *    std::getline(ss, p.name, ',');
 *    std::getline(ss, p.surname, ',');
 *    std::getline(ss, p.lastVisited, ',');
 *      - Extracts the CSV fields (patientID, name, surname, lastVisited) one by one.
 *      - The delimiter ',' ensures proper separation of values.
 *
 * 7) if (!patientID.empty()) { ... }
 *      - Ensures that the line contains a valid patientID before processing.
 *
 * 8) p.patientID = std::stoi(patientID);
 *      - Converts the patientID from string to integer.
 *      - std::stoi throws an exception if the string is not a valid number (could be extended with try/catch for safety).
 *
 * 9) Trim leading spaces for each field
 *      - CSV fields may have extra spaces after commas.
 *      - Removes leading space for name, surname, lastVisited.
 *      - Improves data consistency and prevents errors in later processing.
 *
 * 10) patients.push_back(p);
 *      - Adds the constructed Patient struct to the vector.
 *      - Preserves the order of patients as read from the file.
 *
 * 11) file.close();
 *      - Closes the file to free system resources.
 *
 * Result:
 * - After this function executes, 'patients' contains all valid patient records
 *   from the file and is ready for further processing (e.g., BST insertion, sorting, display).
 */
void readPatientsFromFile(std::vector<Patient>& patients) {
    std::ifstream file("patient_list.txt");
    if (!file.is_open()) {
        std::cerr << "Error: Could not open patient_list.txt" << std::endl;
        return;
    }

    std::string line;

    // Skip the header line
    std::getline(file, line);

    // Read each line
    while (std::getline(file, line)) {
        std::stringstream ss(line);
        Patient p;
        std::string patientID;

        std::getline(ss, patientID, ',');
        std::getline(ss, p.name, ',');
        std::getline(ss, p.surname, ',');
        std::getline(ss, p.lastVisited, ',');

        // Trim spaces if needed
        if (!patientID.empty()) {
            p.patientID = std::stoi(patientID);
            // remove leading spaces
            if (!p.name.empty() && p.name[0] == ' ') p.name.erase(0, 1);
            if (!p.surname.empty() && p.surname[0] == ' ') p.surname.erase(0, 1);
            if (!p.lastVisited.empty() && p.lastVisited[0] == ' ') p.lastVisited.erase(0, 1);

            patients.push_back(p);
        }
    }

    file.close();
}
