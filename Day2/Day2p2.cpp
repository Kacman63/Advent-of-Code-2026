#include <iostream>
#include <fstream>
#include <string>
#include <vector>

int countDistanceTraveled(std::vector<char>);

int main() {

    std::ifstream file("Day2/Input.txt");
    std::vector<char> inputDirections;

    char direction;

    if(file.is_open()){

        while(file.get(direction)){
            if(direction == '\n' || direction == '\r'){
                continue;
            }

            inputDirections.push_back(direction);
            //array of chars length = 1001
        }

        file.close();
        
    } else {
        //file error
    }

    
    std::cout << countDistanceTraveled(inputDirections);

    return 0;
}

enum position {RED, ORANGE, YELLOW, GREEN, BLUE, VIOLET};
//Enums lets us do some trickery to avoid lots of nested if else statements
position lastLetter = RED;

//to get longest traveled, RED -> Violet -> Blue -> Green -> Yellow-> Orange

int totalDistance = 0;

int numColors[6] = {0};

int countDistanceTraveled(std::vector<char> v) {

    for(int i = 0; i < v.size(); i++){

        if(v[i] == 'r'){
            numColors[0] += 1;
        } else if(v[i] == 'o'){
            numColors[1] += 1;
        } else if(v[i] == 'y'){
            numColors[2] += 1;
        } else if(v[i] == 'g'){
            numColors[3] += 1;
        } else if(v[i] == 'b'){
            numColors[4] += 1;
        } else if(v[i] == 'v'){
            numColors[5] += 1;
        } 
    }

    return 1 + (6 * (numColors[0] - 1) + 5) + (6 * (numColors[5] - 1) + 5) + (6 * (numColors[4] - 1) + 5) + (6 * (numColors[3] - 1) + 5) + (6 * (numColors[2] - 1) + 5) + (6 * (numColors[1] - 1) + 5);
    
}