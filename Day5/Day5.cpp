#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <algorithm>

int calculateInstructions(std::vector<char>);
void calculateTimePassed(double);

class button;
class multiplyButton;
class divideButton;
class aToBButton;
class addNumberButton;
class octalButton;
class backspaceButton;

button* determineButton(std::string);
void bruteForceButtons(std::vector<int>&, int);
void pressButtons(std::vector<int>&);

std::vector<button*> buttons;

int sumOfCombo3 = 0;
int runningCount = 0;

int main() {

    clock_t start = clock();

    std::ifstream file("Day5/Input.txt");
    

    char nextInputChar;
    std::string inputInstruction = "";

    if(file.is_open()){

        while(file.get(nextInputChar)){

            
            if(nextInputChar == '[' || nextInputChar == ']'){
                continue;
            } else if(nextInputChar == ' '){

                buttons.push_back(determineButton(inputInstruction));
                inputInstruction = "";
                continue;
            }

            inputInstruction += nextInputChar;

        }

        if (!inputInstruction.empty()) {
            inputInstruction.erase(std::remove(inputInstruction.begin(), inputInstruction.end(), '\r'), inputInstruction.end());
            inputInstruction.erase(std::remove(inputInstruction.begin(), inputInstruction.end(), '\n'), inputInstruction.end());
            buttons.push_back(determineButton(inputInstruction));
        }

        file.close();
        
    } else {
        //file error
    }

    std::vector<int> buttonCombo = {};
    bruteForceButtons(buttonCombo, 3);

    std::cout << sumOfCombo3 << std::endl;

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

void bruteForceButtons(std::vector<int>& combo, int maxDepth){

    // Process current combination
    if(!combo.empty()){
        pressButtons(combo);
    }

    // Stop when maximum presses is reached
    if(combo.size() == maxDepth){
        return;
    }

    // Try every available button
    for(int i = 0; i < buttons.size(); i++){

        combo.push_back(i);

        bruteForceButtons(combo, maxDepth);

        combo.pop_back();
    }
}



class button{
    public:
    
    virtual int pressButton(){
        //std::cout << "Default Button Pressed \n";
        return 0;
    }
};

class multiplyButton : public button {
    public:
        int amount = 0;

        multiplyButton(int in){
            amount = in;
            std::cout << "Created Multiply Button \n";
        }

        int pressButton(){

            std::cout << "Multiply Button Pressed ";
            return pressMultiplyButton(this->amount);
        }

        int pressMultiplyButton(int in){
            return runningCount * in;
        }
};

class divideButton : public button {
    public:
        int amount = 0;

        divideButton(int in){
            amount = in;
            std::cout << "Created Divide Button \n";
        }

        int pressButton(){

            std::cout << "Divide Button Pressed ";
            return pressDivideButton(this->amount);
        }

        int pressDivideButton(int in){
            return runningCount / in;
        }
};

class addNumberButton : public button {
    public:
        int amount = 0;

        addNumberButton(int in){
            amount = in;
            std::cout << "Created Add Number Button \n";
        }

        int pressButton(){
            std::cout << "Add Number Button Pressed ";
            int out = pressAddNumberButton(std::to_string(this->amount));
            return out;
        }

        int pressAddNumberButton(std::string in){
            if(runningCount == 0){
                return std::stoi(in);
            }

            return std::stoi(std::to_string(runningCount) += in);
        }
};

class AtoBButton : public button{
    public:
        char low = 0;
        char high = 0;

        AtoBButton(int inLow, int inHigh){
            low = std::to_string(inLow).at(0);
            high = std::to_string(inHigh).at(0);;
            std::cout << "Created A To B Button \n";
        }   

        int pressButton(){
            std::cout << "A to B Button Pressed ";
            int out = std::stoi(pressAtoBButton(std::to_string(runningCount)));
            return out;
        }

        std::string pressAtoBButton(std::string in){
            for(int i = 0; i < in.length(); i++){
                if(in.at(i) == low){
                    in.at(i) = high;
                }
            }
            return in;
        }
};

class octalButton : public button{
    public:

    octalButton(){
        std::cout << "Created Octal Button \n";
    }

    int pressButton(){
        std::cout << "Octal Button Pressed ";
        return std::stoi(pressOctalButton(std::to_string(runningCount)));
    }

    std::string pressOctalButton(std::string in){
        int convertToOctal = std::stoi(in);

        if(convertToOctal == 0){
            return "0";
        }

        std::string octal = "";

        while (convertToOctal > 0) {
            octal += std::to_string(convertToOctal % 8);
            convertToOctal /= 8;
        }

        std::reverse(octal.begin(), octal.end());
        return octal;
    }
};

class backspaceButton : public button{
    public:

    backspaceButton(){
        std::cout << "Created Backspace Button \n";
    }

    int pressButton(){
        std::cout << "Backspace Button Pressed ";
        return std::stoi(pressBackSpaceButton(std::to_string(runningCount)));
    }

    std::string pressBackSpaceButton(std::string in){
        if(in.empty()){
            return "0";
        }
        in.pop_back();
                if(in.empty()){
            return "0";
        }
        return in;
    }
};

std::vector<int> numbersReached = {0};

void pressButtons(std::vector<int>& combo){
    for(int i = 0; i < combo.size(); i++){
        runningCount = buttons[combo[i]]->pressButton();
        std::cout << runningCount << " \n";
    }
    std::cout << " \n";
    
    auto positionOfNumber = std::find(numbersReached.begin(), numbersReached.end(), runningCount);

    if(positionOfNumber == numbersReached.end()){
        numbersReached.push_back(runningCount);
        sumOfCombo3 += runningCount;
    }
    runningCount = 0;
}

button* determineButton(std::string inputInstruction) {

    if (inputInstruction.empty()) {
        throw std::invalid_argument("Empty instruction");
    }

    switch (inputInstruction[0]) {

        case '*':
            return new multiplyButton(std::stoi(inputInstruction.substr(1)));

        case '/':
            return new divideButton(std::stoi(inputInstruction.substr(1)));

        case 'o':
            return new octalButton();

        case 'b':
            return new backspaceButton();

        default:
            if (inputInstruction.length() == 1) {
                return new addNumberButton(std::stoi(inputInstruction));
            }

            if (inputInstruction.length() == 4) {
                int numLow = std::stoi(inputInstruction.substr(0, 1));
                int numHigh = std::stoi(inputInstruction.substr(3, 1));

                return new AtoBButton(numLow, numHigh);
            }

            std::cout << "Unknown instruction: " << inputInstruction << "\n";
            throw std::invalid_argument("Unknown instruction");

    }
}
