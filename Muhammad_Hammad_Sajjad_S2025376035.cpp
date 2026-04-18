#include <iostream>
using namespace std;

/* ===========================
   Q1 - Arrays & Searching
   =========================== */
   
// Q1.A.1: Contiguous memory allocation means array elements are stored side by side in RAM.
// Arrays use this because it allows direct calculation of an element’s address using base + index.
// Advantage: Access time is O(1), meaning any element can be reached instantly without traversal.

// Q1.A.2: A memory leak happens when dynamically allocated memory is never released.
// Example: int* arr = new int[100]; if we forget to call delete[] arr, memory stays occupied.
// In long-running programs this wastes memory and slows performance.

// Q1.A.3: A static array has fixed size decided at compile time, while a dynamic array can grow/shrink at runtime.
// Fixed size matters because memory is pre-allocated and cannot adjust if more elements are needed.
// Dynamic arrays (like vector in C++) solve this limitation but add overhead.

// Q1.A.4: Array access is O(1) because index directly maps to memory address.
// Linked List access is O(n) since we must traverse node by node to reach the desired element.


int linearSearch(int arr[], int n, int key) 
{
    for (int i = 0; i < n; i++) 
	if (arr[i] == key) 
	return i;
    return -1;
}
void findMinMax(int arr[], int n, int &minVal, int &maxVal)
{
    minVal = arr[0]; 
	maxVal = arr[0];
    for (int i = 1; i < n; i++) 
	{
        if (arr[i] < minVal) 
		minVal = arr[i];
        if (arr[i] > maxVal) 
		maxVal = arr[i];
    }
}

/* ===========================
   Q2 - Bubble Sort
   =========================== */
   
// Q2.A.1: Bubble Sort works by repeatedly comparing adjacent elements and swapping them if out of order.
// After each pass, the largest element "bubbles" to the end of the array.
// This continues until the array is sorted or no swaps are needed.

// Q2.A.2: Time complexity: Best case O(n) with optimization flag (already sorted), Average O(n^2), Worst O(n^2).
// The optimization flag stops the algorithm early if no swaps occur in a pass.

// Q2.A.3: Bubble Sort vs Selection Sort:
// Bubble Sort does many swaps but is simple to understand.
// Selection Sort does fewer swaps but requires scanning the array for minimum each time.
// Bubble is good for teaching basics, Selection is better when swap cost is high.


int bubbleSort(int arr[], int n) 
{
    int swaps = 0;
    for (int i = 0; i < n-1; i++) 
	{
        bool swapped = false;
        for (int j = 0; j < n-i-1; j++) 
		{
            if (arr[j] > arr[j+1]) 
			{
                swap(arr[j], arr[j+1]);
                swaps++; 
				swapped = true;
            }
        }
        cout << "Pass " << i+1 << ": ";
        for (int k = 0; k < n; k++) 
		cout << arr[k] << " ";
        cout << endl;
        if (!swapped) break;
    }
    return swaps;
}

/* ===========================
   Q3 - Binary Search
   =========================== */
   
// Q3.A.1: Prerequisite: Array must be sorted. Without sorting, binary search cannot correctly decide which half to eliminate.
// This condition matters because the algorithm relies on order to cut search space in half.

// Q3.A.2: Dry run on {2,5,8,12,16,23,38,45}, key=23:
// Step1: low=0, high=7, mid=3 -> arr[3]=12 (key > 12, so search right half).
// Step2: low=4, high=7, mid=5 -> arr[5]=23 found. Done.

// Q3.A.3: Linear Search is O(n) because it checks each element one by one.
// Binary Search is O(log n) because it halves the search space each step.
// Intuitively, for large arrays, log n grows much slower than n, so binary search is far faster.


int binarySearch(int arr[], int n, int key, int &iterations) 
{
    int low = 0, high = n-1;
    iterations = 0;
    while (low <= high) 
	{
        iterations++;
        int mid = (low + high) / 2;
        if (arr[mid] == key) 
		return mid;
        else if (arr[mid] < key) 
		low = mid + 1;
        else 
		high = mid - 1;
    }
    return -1;
}

/* ===========================
   Q4 - Complexity Analysis
   =========================== */
   
// Q4.A.1: Big O notation describes how runtime or space grows with input size n.
// We use Big O instead of seconds because hardware speed varies, but growth rate is universal.

// Q4.A.2: Big O = worst case (maximum work), Big O = best case (minimum work), Big T = tight bound (average/typical).
// Analogy: Driving to university: worst case (traffic jam), best case (empty road), tight bound (normal rush hour).

// Q4.A.3: Ranking fastest to slowest: O(1) > O(log n) > O(n) > O(n log n) > O(n^2).

// Q4.A.4: Space Complexity measures extra memory used.
// If a function creates a temporary array of size n, its space complexity is O(n) because memory grows with input size.

// Q4.A.5: Student’s claim is wrong. Faster computer helps small inputs, but asymptotically O(n log n) always beats O(n^2) for large n.


// Nested loop O(n^2)
void nestedLoop(int arr[], int n) 
{
    for (int i = 0; i < n; i++)
    for (int j = 0; j < n; j++) 
	arr[i] += arr[j];
}
// Single loop O(n)
void singleLoop(int arr[], int n) 
{
    for (int i = 0; i < n; i++) 
	arr[i]++;
}

// Check if all elements of A exist in B
bool checkArrays(int A[], int B[], int n) 
{
    for (int i = 0; i < n; i++) 
	{
        bool found = false;
        for (int j = 0; j < n; j++) 
		if (A[i] == B[j]) 
		found = true; break; 
        if (!found) return false;
    }
    return true;
}
// Efficient approach: Use hash set (O(n)).

/* ===========================
   Q5 - Singly Linked List
   =========================== */
   
// Q5.A.1: A Singly Linked List is a chain of nodes where each node stores data and a pointer to the next node.
// Unlike arrays, nodes are scattered in memory and linked via pointers, not contiguous.

// Q5.A.2: Time complexities:
// Insert at head: O(1) because we just adjust head pointer.
// Insert at tail: O(n) if no tail pointer, because we must traverse to the end.
// Delete by value: O(n) because we may need to search through the list.

// Q5.A.3: If we remove a node without calling delete, memory is not freed.
// This is called a memory leak. To avoid it, always call delete on removed nodes.


struct Node 
{
    int data;
    Node* next;
    Node(int val) : data(val), next(NULL) {}
};

class LinkedList 
{
    Node* head;
public:
    LinkedList() : head(NULL) {}
    void insertAtHead(int val) 
	{
        Node* newNode = new Node(val);
        newNode->next = head;
        head = newNode;
    }
    void insertAtTail(int val) 
	{
        Node* newNode = new Node(val);
        if (!head) 
        {
		head = newNode; 
		return; 
	    }
        Node* temp = head;
        while (temp->next) 
		temp = temp->next;
        temp->next = newNode;
    }
    void display() 
	{
        Node* temp = head;
        while (temp) 
		{ 
		    cout << temp->data << " -> "; 
			temp = temp->next; 
		}
        cout << "NULL" << endl;
    }
    void deleteByValue(int val) 
	{
        if (!head) return;
        if (head->data == val) 
		{
            Node* temp = head;
            head = head->next;
            delete temp;
            return;
        }
        Node* temp = head;
        while (temp->next && temp->next->data != val) 
		temp = temp->next;
        if (temp->next) 
		{
            Node* delNode = temp->next;
            temp->next = temp->next->next;
            delete delNode;
        } 
		else cout << val << " not found in list" << endl;
    }
};

/* ===========================
   MAIN FUNCTION
   =========================== */
int main() 
{
    int arr1[10] = {4,15,7,23,1,9,42,18,6,30};
    cout << "Linear Search for 42: " << linearSearch(arr1,10,42) << endl;
    int minVal, maxVal; 
	findMinMax(arr1,10,minVal,maxVal);
    cout << "Min=" << minVal << ", Max=" << maxVal << endl;

    int arr2[] = {64,34,25,12,22,11,90};
    int n2 = 7;
    cout << "Bubble Sort process:" << endl;
    int totalSwaps = bubbleSort(arr2,n2);
    cout << "Total swaps = " << totalSwaps << endl;

    int arr3[] = {2,5,8,12,16,23,38,45,56,72};
    int iterations; 
	int idx = binarySearch(arr3,10,56,iterations);
    cout << "Binary Search result: " << idx << ", Iterations=" << iterations << endl;
    idx = binarySearch(arr3,10,100,iterations);
    cout << "Binary Search result (not found): " << idx << ", Iterations=" << iterations << endl;

    int arr4[5] = {1,2,3,4,5};
    nestedLoop(arr4,5); 
	singleLoop(arr4,5);
    int A[3] = {1,2,3}, B[3] = {3,2,1};
    cout << "Check Arrays: " << (checkArrays(A,B,3) ? "True" : "False") << endl;

    LinkedList list;
    list.insertAtHead(10);
    list.insertAtTail(20);
    list.insertAtHead(5);
    list.insertAtTail(30);
    list.insertAtTail(40);
    cout << "Initial List: "; 
	list.display();
	
	
}
