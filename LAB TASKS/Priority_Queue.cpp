#include <iostream>
#include <string>

// ACTIVITY 1 & 2
class PriorityQueue{

private:
    int H[50];
    int size;

    // Function to return the parent index
    int parent(int i){
        return (i - 1) / 2;
    }

    // Function to shift up the node
    void shiftUp(int i){
        while (i > 0 && H[parent(i)] < H[i]){
            int temp = H[parent(i)];
            H[parent(i)] = H[i];
            H[i] = temp;

            i = parent(i);
        }
    }

    // Function to return left child index
    int leftChild(int i){
        return (2 * i) + 1;
    }

    // Function to return right child index
    int rightChild(int i){
        return (2 * i) + 2;
    }

    // Function to shift down the node
    void shiftDown(int i){
        int maxIndex = i;

        int l = leftChild(i);

        if (l <= size && H[l] > H[maxIndex]){
            maxIndex = l;
        }

        int r = rightChild(i);

        if (r <= size && H[r] > H[maxIndex]){
            maxIndex = r;
        }

        if (i != maxIndex){
            int temp = H[i];
            H[i] = H[maxIndex];
            H[maxIndex] = temp;

            shiftDown(maxIndex);
        }
    }

public:

    PriorityQueue(){
        size = -1;
    }

    // ACTIVITY 1
    // Function to insert an element
    void insert(int p){
        if (size == 49){
            std::cout << "\nPriority Queue is Full";
            return;
        }

        size = size + 1;
        H[size] = p;

        shiftUp(size);
    }

    // ACTIVITY 2
    // Function to extract maximum priority
    int extractMax(){
        if (size == -1){
            std::cout << "\nPriority Queue is Empty";
            return -1;
        }

        int result = H[0];

        H[0] = H[size];
        size = size - 1;

        if (size >= 0){
            shiftDown(0);
        }

        return result;
    }

    // Function to display the heap
    void display(){
        if (size == -1){
            std::cout << "\nPriority Queue is Empty";
        }else{
            for (int i = 0; i <= size; i++){
                std::cout << H[i] << " ";
            }
        }
    }
};

// GRADED LAB TASK 1

struct Patient{
    int id;
    std::string name;
    std::string condition;
    int priority;
};

class HospitalPriorityQueue{

private:
    Patient H[50];
    int size;

    // Function to return parent index
    int parent(int i){
        return (i - 1) / 2;
    }

    // Function to shift up
    void shiftUp(int i){
        while (i > 0 && H[parent(i)].priority < H[i].priority){

            Patient temp = H[parent(i)];
            H[parent(i)] = H[i];
            H[i] = temp;

            i = parent(i);
        }
    }

    // Function to return left child index
    int leftChild(int i){
        return (2 * i) + 1;
    }

    // Function to return right child index
    int rightChild(int i){
        return (2 * i) + 2;
    }

    // Function to shift down
    void shiftDown(int i){
        int maxIndex = i;

        int l = leftChild(i);

        if (l <= size && H[l].priority > H[maxIndex].priority){
            maxIndex = l;
        }

        int r = rightChild(i);

        if (r <= size && H[r].priority > H[maxIndex].priority){
            maxIndex = r;
        }

        if (i != maxIndex){
            Patient temp = H[i];
            H[i] = H[maxIndex];
            H[maxIndex] = temp;

            shiftDown(maxIndex);
        }
    }

public:

    HospitalPriorityQueue(){
        size = -1;
    }

    // Function to register a patient
    void registerPatient(int id, std::string name,
                         std::string condition, int priority){

        if (size == 49){
            std::cout << "\nHospital Queue is Full";
            return;
        }

        size++;

        H[size].id = id;
        H[size].name = name;
        H[size].condition = condition;
        H[size].priority = priority;

        shiftUp(size);

        std::cout << "\nPatient Registered: " << name;
    }

    // Function to serve highest priority patient
    void servePatient(){

        if (size == -1){
            std::cout << "\nNo patients in the queue";
            return;
        }

        Patient result = H[0];

        std::cout << "\n\nPatient Served";
        std::cout << "\nPatient ID: " << result.id;
        std::cout << "\nPatient Name: " << result.name;
        std::cout << "\nCondition: " << result.condition;
        std::cout << "\nPriority: " << result.priority;

        H[0] = H[size];
        size--;

        if (size >= 0){
            shiftDown(0);
        }
    }

    // Function to display patients
    void display(){

        if (size == -1){
            std::cout << "\nNo patients registered";
        }else{
            std::cout << "\n\nHospital Patient Queue";

            for (int i = 0; i <= size; i++){
                std::cout << "\n\nPatient ID: " << H[i].id;
                std::cout << "\nName: " << H[i].name;
                std::cout << "\nCondition: " << H[i].condition;
                std::cout << "\nPriority: " << H[i].priority;
            }
        }
    }
};

int main(){

    // ACTIVITY 1
    PriorityQueue pq1;

    pq1.insert(40);
    pq1.insert(20);
    pq1.insert(60);
    pq1.insert(10);
    pq1.insert(50);

    std::cout << "\nACTIVITY 1";
    std::cout << "\nPriority Queue: ";
    pq1.display();

    std::cout << "\n\n";

    // ACTIVITY 2
    std::cout << "ACTIVITY 2";

    std::cout << "\nExtracted Maximum: " << pq1.extractMax();

    std::cout << "\nPriority Queue After Deletion: ";
    pq1.display();

    std::cout << "\n\n";

    // GRADED LAB TASK 1
    HospitalPriorityQueue hospital;

    std::cout << "GRADED LAB TASK 1";

    hospital.registerPatient(1, "Ali", "Normal", 1);
    hospital.registerPatient(2, "Ahmed", "Critical", 3);
    hospital.registerPatient(3, "Usman", "Urgent", 2);
    hospital.registerPatient(4, "Hassan", "Critical", 3);
    hospital.registerPatient(5, "Bilal", "Normal", 1);

    hospital.display();

    hospital.servePatient();

    std::cout << "\n\nQueue After Serving Patient";
    hospital.display();

    return 0;
}
