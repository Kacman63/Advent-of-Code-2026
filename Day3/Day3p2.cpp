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

int findSquares(int row, int col){
//row, col guarnteed to be #

    int squaresFound = 0;
    int startingPointX = row;
    int startingPointY = col;

    for(int x = row; x < width; x++){
        for(int y = col; y < height; y++){
            
            if(inputGrid[x][y] != '#'){
                continue;
            }

            int dy = y - startingPointY;
            int dx = x - startingPointX; 

            int bottomRightX = x - dy;
            int bottomRightY = y + dx;
            
            int bottomLeftX = startingPointX - dy;
            int bottomLeftY = startingPointY + dx;

            if(dx == 0){
                continue;
            }

            if(bottomLeftX < 0 || bottomRightY >= height){
                continue;
            }

            if(bottomRightX == startingPointX - x){
                continue;
            }

            

            if(inputGrid[bottomRightX][bottomRightY] == '#' && inputGrid[bottomLeftX][bottomLeftY] == '#'){

                std::cout << "Square Found, dx and dy: " << dx << "  " << dy << std::endl;
                std::cout << startingPointX << "," << startingPointY << "  " << x << "," << y
                 << "  " << bottomRightX << "," << bottomRightY << "  " << bottomLeftX << "," << bottomLeftY << std::endl;
                squaresFound++;
            }





        }
    }

    return squaresFound;

}