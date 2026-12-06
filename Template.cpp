#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <algorithm>

using namespace std;

void calculateTimePassed(clock_t);

auto output = 0;
vector<char> inputs;

int main() {

    clock_t start = clock();

    ifstream file("DayXX/Input.txt");

    char inputValue;

    if(file.is_open()){

        while(file.get(inputValue)){

            inputs.push_back(inputValue);

        }

        file.close();   
    } else {
        //file error
    }
    
    cout << output << endl;

    calculateTimePassed(start);
    return 0;
}

void calculateTimePassed(clock_t start){
    clock_t end = clock();
    double elapsedTime = double(end - start) / CLOCKS_PER_SEC;

    if(elapsedTime >= 1.0){
        cout << "Execution time: " << elapsedTime << " seconds\n";
    }
    else if(elapsedTime >= 0.001){
        cout << "Execution time: " << elapsedTime * 1000 << " milliseconds\n";
    }
    else if(elapsedTime >= 0.000001){
        cout << "Execution time: " << elapsedTime * 1000000 << " microseconds\n";
    }
    else {
        cout << "Execution time: " << elapsedTime * 1000000000 << " nanoseconds\n";
    }
}

