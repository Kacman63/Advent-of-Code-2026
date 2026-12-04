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

int totalDistance = 0;

int countDistanceTraveled(std::vector<char> v) {

    int index = 0;
    int distanceTraveled;

    while(index != v.size()){

        if(v[index] == 'r'){
            //Reads the integer of the enum directly to calculate distance
            distanceTraveled = static_cast<int>(RED) - static_cast<int>(lastLetter);
            if(distanceTraveled <= 0){
                distanceTraveled += 6;
            }

            lastLetter = RED;

        } else if(v[index] == 'o'){

            distanceTraveled = static_cast<int>(ORANGE) - static_cast<int>(lastLetter);
            if(distanceTraveled <= 0){
                distanceTraveled += 6;
            }
            lastLetter = ORANGE;

        } else if(v[index] == 'y'){

            distanceTraveled = static_cast<int>(YELLOW) - static_cast<int>(lastLetter);
            if(distanceTraveled <= 0){
                distanceTraveled += 6;
            }
            lastLetter = YELLOW;

        } else if(v[index] == 'g'){

            distanceTraveled = static_cast<int>(GREEN) - static_cast<int>(lastLetter);
            if(distanceTraveled <= 0){
                distanceTraveled += 6;
            }
            lastLetter = GREEN;

        } else if(v[index] == 'b'){

            distanceTraveled = static_cast<int>(BLUE) - static_cast<int>(lastLetter);
            if(distanceTraveled <= 0){
                distanceTraveled += 6;
            }
            lastLetter = BLUE;
            
        } else if(v[index] == 'v'){

            distanceTraveled = static_cast<int>(VIOLET) - static_cast<int>(lastLetter);
            if(distanceTraveled <= 0){
                distanceTraveled += 6;
            }
            lastLetter = VIOLET;
        }

        index++;
        totalDistance += distanceTraveled;
        std::cout << distanceTraveled;

    }

    std::cout << std::endl << "Reached output" << std::endl;
    return totalDistance;

}