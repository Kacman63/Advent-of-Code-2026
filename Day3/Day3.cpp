#include <iostream>
#include <fstream>
#include <string>
#include <vector>

int countTreeSquares();
int findSquares(int, int);

    int width = 0;
    int height = 0;

    std::vector<std::vector<char>> inputGrid;

int main() {

    std::ifstream file("Day3/Input.txt");



    if(file.is_open()) {

    char input;
    std::vector<char> row;

    while(file.get(input)){

        if(input == '\n'){

            inputGrid.push_back(row);
            row.clear();
            continue;
        }

        row.push_back(input);

    }

    if(!row.empty()){
        inputGrid.push_back(row);
    }


    width = inputGrid.size();
    height = inputGrid[0].size();

    file.close();

} else {
    // file error
}

    std::cout << countTreeSquares();
    std::cout << std::endl;

    return 0;
}

int countTreeSquares(){

    int totalSquares = 0;

    for(int x = 0; x < width; x++){
        for(int y = 0; y < height; y++){

            if(inputGrid[x][y] == '#'){
                totalSquares += findSquares(x, y);
            }

        }
    }

    return totalSquares;
    
}

int findSquares(int x, int y){
//xy guarnteed to be #

    int squaresFound = 0;
    int startingPoint = x;
    x++;

    for(x; x < width; x++){
        
        if(inputGrid[x][y] != '#'){
            continue;
        }
        //x + squarewidth, y guarnteed to be # so only 2 more to check
        int squareLength = x - startingPoint;

        if(squareLength == 0){
            continue;
        }

        if(x < 50 && y < 50){
            std::cout << "Checking length: " << squareLength << std::endl;
        }

        if(y + squareLength >= height){
            continue;
            //prevent out of bounds, x already capped
        }

        if(inputGrid[x][y + squareLength] == '#' && inputGrid[startingPoint][y + squareLength] == '#'){
            if(x < 50 && y < 50){
                std::cout << "Square: (" << startingPoint << ", " << y << ") to (" << x << ", " << y + squareLength << ")" << " | Length: " << squareLength << std::endl;
            }
            squaresFound++;
        }
    }

    return squaresFound;

}