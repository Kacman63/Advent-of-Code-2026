#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <algorithm>
#include <cctype>

using namespace std;

void calculateTimePassed(clock_t);
vector<int> recursiveSearch(string inputInstructions);
vector<int> findPosOf(string input);

vector<int> output = {-1, -1};
vector<string> inputs;

int main()
{

    clock_t start = clock();

    ifstream file("Day7/Input.txt");

    string inputValue;

    if (file.is_open())
    {

        while (getline(file, inputValue))
        {

            inputs.push_back(string(inputValue));
        }

        file.close();
    }
    else
    {
        // file error
    }

    output = recursiveSearch("X");

    cout << output[0] << ", " << output[1] << endl;

    calculateTimePassed(start);
    return 0;
}

vector<int> recursiveSearch(string inputInstructions)
{

    inputInstructions.erase(
        remove_if(inputInstructions.begin(), inputInstructions.end(),
                  [](unsigned char c)
                  { return isspace(c); }),
        inputInstructions.end());

    cout << "Searching " << inputInstructions << endl;

    for (int i = 0; i < inputs.size(); i++)
    {

        if (inputs[i].substr(0, inputInstructions.length()) == inputInstructions &&
            (inputs[i].length() == inputInstructions.length() ||
             isspace(inputs[i][inputInstructions.length()])))
        {

            cout << "Finding " << inputInstructions << endl;

            string testCase;

            testCase = inputInstructions + " is at ";

            cout << "Looking for: [" << testCase << "]" << endl;

            if (inputs[i].substr(0, testCase.length()) == testCase)
            {
                return findPosOf(testCase.substr(0, testCase.find(" is at ")));
            }

            testCase = inputInstructions + " is between ";

            if (inputs[i].substr(0, testCase.length()) == testCase)
            {
                size_t andPos = inputs[i].find(" and ");

                if (andPos == string::npos)
                    continue;

                auto output1 = findPosOf(
                    inputs[i].substr(testCase.length(),
                                     andPos - testCase.length()));

                auto output2 = findPosOf(
                    inputs[i].substr(andPos + 5));

                if (output1[0] == -1 || output2[0] == -1)
                    continue;

                return {
                    (output1[0] + output2[0]) / 2,
                    (output1[1] + output2[1]) / 2};
            }

            testCase = inputInstructions + " is ";

            cout << "Looking for: [" << testCase << "]" << endl;

            if (inputs[i].substr(0, testCase.length()) == testCase)
            {

                int xOffset = stoi(inputs[i].substr(testCase.length(), inputs[i].find(',') - testCase.length()));
                int yOffset = stoi(inputs[i].substr(inputs[i].find(',') + 1, inputs[i].find(" from") - testCase.length()));

                auto output1 = findPosOf(inputs[i].substr(inputs[i].find(" from") + 5));

                if (output1[0] == -1 || output1[1] == -1)
                {
                    continue;
                }

                return {output1[0] + xOffset, output1[1] + yOffset};
            }
        }
    }

    return {-1, -1};
}

vector<int> findPosOf(string input)
{

    input = input + " is at ";

    for (int i = 0; i < inputs.size(); i++)
    {

        if (inputs[i].substr(0, input.length()) == input)
        {

            size_t comma = inputs[i].find(',');

            int x = stoi(inputs[i].substr(input.length(), comma - input.length()));
            int y = stoi(inputs[i].substr(comma + 1));

            cout << input << x << ", " << y << endl;

            return {x, y};
        }
    }

    // Only recursively search if no direct position was found
    return recursiveSearch(input.substr(0, input.find(" is at ")));
}

void calculateTimePassed(clock_t start)
{
    clock_t end = clock();
    double elapsedTime = double(end - start) / CLOCKS_PER_SEC;

    if (elapsedTime >= 1.0)
    {
        cout << "Execution time: " << elapsedTime << " seconds\n";
    }
    else if (elapsedTime >= 0.001)
    {
        cout << "Execution time: " << elapsedTime * 1000 << " milliseconds\n";
    }
    else if (elapsedTime >= 0.000001)
    {
        cout << "Execution time: " << elapsedTime * 1000000 << " microseconds\n";
    }
    else
    {
        cout << "Execution time: " << elapsedTime * 1000000000 << " nanoseconds\n";
    }
}
