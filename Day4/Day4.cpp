#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <algorithm>

int calculateInstructions(std::vector<char>);
void calculateTimePassed(double);


int main() {

    clock_t start = clock();

    std::ifstream file("Day4/Input.txt");
    std::vector<char> barcodeInput;

    char barcode;
    int numInstructions = 0;

    if(file.is_open()){

        while(file.get(barcode)){

            
            if(barcode == '\n' || barcode == '\r'){
                numInstructions += calculateInstructions(barcodeInput);
                barcodeInput.clear();
                continue;
            }
            
            barcodeInput.push_back(barcode);

        }

        file.close();
        
    } else {
        //file error
    }
    
    std::cout << numInstructions << std::endl;

    clock_t end = clock();
    double elapsedTime = double(end - start) / CLOCKS_PER_SEC;
    calculateTimePassed(elapsedTime);

    return 0;
}

void calculateTimePassed(double elapsedTime){
    if(elapsedTime >= 1.0){
        std::cout << "Execution time: " << elapsedTime << " seconds\n";
    }
    else if(elapsedTime >= 0.001){
        std::cout << "Execution time: " << elapsedTime * 1000 << " milliseconds\n";
    }
    else if(elapsedTime >= 0.000001){
        std::cout << "Execution time: " << elapsedTime * 1000000 << " microseconds\n";
    }
    else {
        std::cout << "Execution time: " << elapsedTime * 1000000000 << " nanoseconds\n";
    }
}


int calculateInstructions(std::vector<char> barcode){

    for(int patternLength = 1; patternLength < barcode.size(); patternLength++){
        // Brute force with all patterns of every length up to the size of barcode

        char pattern[patternLength];
        std::fill_n(pattern, patternLength, '?');
        
        bool validPattern = true;

        for(int i = 0; i < barcode.size(); i++){

            int patternIndex = i % patternLength;

            if(barcode[i] == '?'){
                // Skip double counting ? in barcode
                continue;
            }

            if(pattern[patternIndex] == '?'){
                pattern[patternIndex] = barcode[i];
                // only adds letters because filtered out ? already
                continue;
            } else if(pattern[patternIndex] == barcode[i]){
                // does it fit pattern ?
                continue;
            }

            validPattern = false;
            break;
        }

        if(validPattern){
            return patternLength;
        }

    }

    // worst case just use size of input
    return barcode.size();

}
