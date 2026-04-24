#include <iostream>
#include <chrono>
#include <algorithm>
using namespace std;

// Node structure for linked list
struct Node {
    int data;
    Node* next;
    Node(int val) : data(val), next(nullptr) {}
};

int main(){
    // Start timing
    auto start = chrono::high_resolution_clock::now();
    
    int n;
    cin >> n;
    
    // Create linked list for profits
    Node* profitHead = nullptr;
    Node* profitTail = nullptr;
    
    // Insert profits into linked list
    for (int i = 0; i < n; i++)
    {
        int val;
        cin >> val;
        Node* newNode = new Node(val);
        if (profitHead == nullptr)
        {
            profitHead = newNode;
            profitTail = newNode;
        }
        else
        {
            profitTail->next = newNode;
            profitTail = newNode;
        }
    }
    
    // Create linked list for fluctuations
    Node* fluctuationHead = nullptr;
    Node* fluctuationTail = nullptr;
    
    // Initialize fluctuation values
    Node* current = profitHead;
    for (int i = 0; i < n; i++)
    {
        int fluctVal = (i == 0) ? current->data : 1000009;
        Node* newNode = new Node(fluctVal);
        if (fluctuationHead == nullptr)
        {
            fluctuationHead = newNode;
            fluctuationTail = newNode;
        }
        else
        {
            fluctuationTail->next = newNode;
            fluctuationTail = newNode;
        }
        current = current->next;
    }
    
    // Calculate minimum fluctuations
    Node* profitCurrent = profitHead;
    Node* fluctuationCurrent = fluctuationHead;
    
    // Skip first element (already set)
    profitCurrent = profitCurrent->next;
    fluctuationCurrent = fluctuationCurrent->next;
    
    while (profitCurrent != nullptr)
    {
        Node* profitCompare = profitHead;
        Node* fluctuationCompare = fluctuationHead;
        
        int minFluct = 1000009;
        
        // Compare with all previous elements
        while (profitCompare != profitCurrent)
        {
            int diff = abs(profitCurrent->data - profitCompare->data);
            minFluct = min(minFluct, diff);
            profitCompare = profitCompare->next;
            fluctuationCompare = fluctuationCompare->next;
        }
        
        fluctuationCurrent->data = minFluct;
        
        profitCurrent = profitCurrent->next;
        fluctuationCurrent = fluctuationCurrent->next;
    }
    
    // Calculate sum
    int sum = 0;
    current = fluctuationHead;
    while (current != nullptr)
    {
        sum += current->data;
        current = current->next;
    }
    
    cout << sum << endl;
    
    // Free allocated memory
    current = profitHead;
    while (current != nullptr)
    {
        Node* temp = current;
        current = current->next;
        delete temp;
    }
    
    current = fluctuationHead;
    while (current != nullptr)
    {
        Node* temp = current;
        current = current->next;
        delete temp;
    }
    
    // End timing
    auto end = chrono::high_resolution_clock::now();
    
    // Calculate duration
    auto duration = chrono::duration_cast<chrono::microseconds>(end - start);
    
    // Output execution time in microseconds
    cout << endl << "Execution time: " << duration.count() << " microseconds" << endl;
    
    // Also output in milliseconds for better readability
    auto duration_ms = chrono::duration_cast<chrono::milliseconds>(end - start);
    cout << "Execution time: " << duration_ms.count() << " milliseconds" << endl;
    
    return 0;
}

