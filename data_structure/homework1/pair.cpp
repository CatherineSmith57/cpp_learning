#include <iostream>
#include <vector>
#include <unordered_map>
using namespace std;

int main(){
    int n;
    cin >> n;
    vector<int> arr(n);
    
    // Read input
    for (int i = 0; i < n; i++) {
        cin >> arr[i];
    }
    
    // Convert 0s to -1 for easier calculation
    for (int i = 0; i < n; i++) {
        if (arr[i] == 0) {
            arr[i] = -1;
        }
    }
    
    unordered_map<int, int> first_occurrence;
    first_occurrence[0] = -1; // Base case: sum 0 at index -1
    
    int max_length = 0;
    int current_sum = 0;
    
    for (int i = 0; i < n; i++) {
        current_sum += arr[i]; // Add current element to running sum
        
        // If we've seen this sum before, calculate subarray length
        if (first_occurrence.find(current_sum) != first_occurrence.end()) {
            int length = i - first_occurrence[current_sum];
            if (length > max_length) {
                max_length = length;
            }
        } else {
            // Store the first time we see this sum
            first_occurrence[current_sum] = i;
        }
    }
    
    cout << max_length;
}
