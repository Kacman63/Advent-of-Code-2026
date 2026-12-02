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

int mode1, mode1Len, mode2, mode2Len, mode3, mode3Len, curRun = 0;
int lastNum = -1;

int findModeAndMultiply(std::vector<int> v){
    for(int i = 0; i < v.size(); i++){

        if(lastNum == v[i]){
            curRun++;
        } else {
            lastNum = v[i];
            curRun = 1;
        }

        if(curRun > mode1Len){
            mode1 = v[i];
            mode1Len = curRun;
        }

        else if(curRun > mode2Len){
            mode2 = v[i];
            mode2Len = curRun;
        }

        else if(curRun > mode3Len){
            mode3 = v[i];
            mode3Len = curRun;
        }

    }
    return mode1 * mode2 * mode3;
}