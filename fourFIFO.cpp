/*
 * Practical 4: Write a program to simulate the FIFO (First-In, First-Out) Page replacement algorithm.
 */

#include <iostream>
#include <algorithm> // For std::max/min (though not strictly necessary here, good practice)
#include <iomanip>   // For formatting output

// We use std:: explicitly instead of 'using namespace std;' for cleaner code

int main() {
    int pages;
    int frames;

    // --- Input Phase ---
    std::cout << "\n--- FIFO Page Replacement Simulation ---\n";
    
    std::cout << "\nEnter the total number of Pages:\t";
    std::cin >> pages;

    if (pages <= 0 || pages > 100) {
        std::cout << "Invalid number of pages. Exiting.\n";
        return 1;
    }

    int ReferenceString[100]; // Array to hold the reference string

    std::cout << "\nEnter reference string values: \n";
    for (int i = 0; i < pages; i++) {
        std::cout << "Value no. " << i + 1 << ":\t";
        std::cin >> ReferenceString[i];
    }
    
    std::cout << "\nWhat are the total number of frames:\t";
    std::cin >> frames;

    if (frames <= 0 || frames > 100) {
        std::cout << "Invalid number of frames. Exiting.\n";
        return 1;
    }

    // --- Setup and Initialization ---
    int frame_array[frames]; // The main memory frames
    int page_faults = 0;
    int next_replace_index = 0; // The index in frame_array to replace next (FIFO counter)
    
    // Initialize frames with a value indicating they are empty
    for (int i = 0; i < frames; i++) {
        frame_array[i] = -1; 
    }

    // --- Simulation Phase ---
    std::cout << "\n--- Simulation ---\n";
    std::cout << "Ref. Page\tFrames\t\tFault\n";
    std::cout << "------------------------------------------\n";

    for (int i = 0; i < pages; i++) {
        int incoming_page = ReferenceString[i];
        bool hit = false;
        
        // 1. Check for a Hit (Page is already in a frame)
        for (int j = 0; j < frames; j++) {
            if (incoming_page == frame_array[j]) {
                hit = true;
                break;
            }
        }
        
        // Output current reference page
        std::cout << incoming_page << "\t\t";

        if (hit) {
            // 2. Page Hit: No change to frames, no fault
            std::cout << "(Hit)\t\tNo\n";
        } else {
            // 3. Page Miss: Must perform replacement
            page_faults++;
            
            // FIFO Logic: Replace the page at the next_replace_index
            frame_array[next_replace_index] = incoming_page;
            
            // Advance the pointer cyclically
            next_replace_index = (next_replace_index + 1) % frames;

            // Output the current state of the frames
            for (int j = 0; j < frames; j++) {
                if (frame_array[j] != -1) {
                    std::cout << frame_array[j] << " ";
                } else {
                    std::cout << "- "; // Empty frame
                }
            }
            std::cout << "\tYes\n";
        }
    }

    // --- Summary ---
    std::cout << "\n------------------------------------------\n";
    std::cout << "Total Page Faults:\t" << page_faults << std::endl;
    
    return 0;
}

