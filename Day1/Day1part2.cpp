#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <algorithm>

int findModeAndMultiply(std::vector<int>);

int main() {

    std::ifstream file("Day1/Input.txt");
    std::vector<int> inputNumbers;

    std::string line;

    if(file.is_open()){

        while(getline(file, line)){
            inputNumbers.push_back(std::stoi(line));
            //unsorted array of ints ~2000
        }

        file.close();
    } else {
        //file error
    }

    std::sort(inputNumbers.begin(), inputNumbers.end());

    std::cout << "Reached output" << std::endl;
    std::cout << findModeAndMultiply(inputNumbers);

    return 0;
}

int mode1, mode1Len, mode2, mode2Len, mode3, mode3Len;

int curRun = 0;
int lastNum = -1;

int findModeAndMultiply(std::vector<int> v) {

    int mode1 = 0, mode2 = 0, mode3 = 0;
    int mode1Len = 10000, mode2Len = 10000, mode3Len = 10000;

    int curRun = 1;

    for (int i = 1; i <= v.size(); i++) {

        if (i < v.size() && v[i] == v[i - 1]) {
            curRun++;
        } else {

            if (curRun < mode1Len) {
                mode3 = mode2;
                mode3Len = mode2Len;

                mode2 = mode1;
                mode2Len = mode1Len;

                mode1 = v[i - 1];
                mode1Len = curRun;
            }
            else if (curRun < mode2Len) {
                mode3 = mode2;
                mode3Len = mode2Len;

                mode2 = v[i - 1];
                mode2Len = curRun;
            }
            else if (curRun < mode3Len) {
                mode3 = v[i - 1];
                mode3Len = curRun;
            }

            curRun = 1;
        }
    }

    return mode1 * mode2 * mode3;
}