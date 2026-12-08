#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <algorithm>
#include <map>
#include <cmath>
#include <queue>
#include <limits>

using namespace std;

void calculateTimePassed(clock_t);
vector<vector<int>> buildGrid();
void printGrid(std::vector<vector<int>> &);
map<int, int> findDistances(int);
vector<int> findElement(std::vector<vector<int>> &, int);

auto output = 0;

// <input, output>
//<key>, <value>
map<int, vector<int>> inputConnections;

int main()
{

    clock_t start = clock();

    ifstream file("Day6/Input.txt");

    string line;
    if (file.is_open())
    {

        while (getline(file, line))
        {
            int currentNode = stoi(line.substr(0, line.find('-')));

            string working = "";

            for (int i = line.find('-') + 1; i < line.size(); i++)
            {

                if (line[i] == ',' || i == line.size() - 1)
                {

                    if (i == line.size() - 1)
                    {
                        working += line[i];
                    }

                    inputConnections[currentNode].push_back(stoi(working));

                    working = "";
                    continue;
                }

                working += line[i];
            }
        }
    }
    else
    {
        // file error
    }

    // Make connections bidirectional
    vector<pair<int, int>> edges;

    for (auto connection : inputConnections)
    {
        for (int neighbor : connection.second)
        {
            edges.push_back({connection.first, neighbor});
        }
    }

    for (auto edge : edges)
    {
        int a = edge.first;
        int b = edge.second;

        auto &connections = inputConnections[b];

        if (find(connections.begin(), connections.end(), a) == connections.end())
        {
            connections.push_back(a);
        }
    }

    // Build grid
    vector<vector<int>> connectedGrid = buildGrid();

    printGrid(connectedGrid);

    // Find center
    if (!connectedGrid.empty())
    {
        output = connectedGrid[connectedGrid.size() / 2][connectedGrid[0].size() / 2];
        cout << "Center Pos: " << output << endl;
    }

    calculateTimePassed(start);
    return 0;
}

vector<int> findElement(std::vector<vector<int>> &connectedGrid, int in)
{

    for (int i = 0; i < connectedGrid.size(); i++)
    {
        for (int j = 0; j < connectedGrid[i].size(); j++)
        {
            if (connectedGrid[i][j] == in)
            {
                return {i, j};
            }
        }
    }
    return {-1, -1};
}

map<int, int> findDistances(int start)
{
    map<int, int> distances;
    queue<int> nodes;

    distances[start] = 0;
    nodes.push(start);

    while (!nodes.empty())
    {
        int current = nodes.front();
        nodes.pop();

        for (int neighbor : inputConnections[current])
        {
            if (distances.find(neighbor) == distances.end())
            {
                distances[neighbor] = distances[current] + 1;
                nodes.push(neighbor);
            }
        }
    }

    return distances;
}

vector<vector<int>> buildGrid()
{
    // Find all four corners
    vector<int> corners;

    for (auto connection : inputConnections)
    {
        if (connection.second.size() == 2)
        {
            corners.push_back(connection.first);
        }
    }

    if (corners.size() != 4)
    {
        cout << "Expected 4 corners, found "
             << corners.size() << endl;
        return {};
    }

    // Choose an arbitrary starting corner
    int A = corners[0];

    map<int, int> distA = findDistances(A);

    // Find the opposite corner (farthest from A)
    int D = -1;
    int maxDistance = -1;

    for (int corner : corners)
    {
        if (corner == A)
            continue;

        if (distA[corner] > maxDistance)
        {
            maxDistance = distA[corner];
            D = corner;
        }
    }

    // The remaining two corners are adjacent to A
    vector<int> remainingCorners;

    for (int corner : corners)
    {
        if (corner != A && corner != D)
            remainingCorners.push_back(corner);
    }

    int B = remainingCorners[0];
    int C = remainingCorners[1];

    // Calculate distances from all three corners
    map<int, int> distB = findDistances(B);
    map<int, int> distC = findDistances(C);

    // Calculate dimensions
    int height = distA[B] + 1;
    int width = distA[C] + 1;

    cout << "Grid dimensions: "
         << height << " x " << width << endl;

    vector<vector<int>> grid(
        height, vector<int>(width, -1)
    );

    // Calculate every node's coordinates
    for (auto node : inputConnections)
    {
        int id = node.first;

        int x = (distA[id] - distB[id] + distA[B]) / 2;
        int y = (distA[id] - distC[id] + distA[C]) / 2;

        if (x < 0 || x >= height ||
            y < 0 || y >= width)
        {
            cout << "Invalid position for node: "
                 << id << endl;
            continue;
        }

        if (grid[x][y] != -1)
        {
            cout << "Position collision at "
                 << x << ", " << y << endl;
            continue;
        }

        grid[x][y] = id;
    }

    return grid;
}

void printGrid(std::vector<vector<int>> &connectedGrid)
{

    for (int i = 0; i < connectedGrid.size(); i++)
    {
        for (int j = 0; j < connectedGrid[i].size(); j++)
        {
            string out = to_string(connectedGrid[i][j]);
            
            int buffers = 4 - out.size();

            for(buffers; buffers > 0; buffers--){
                out += " ";
            }

            cout << out << " ";
        }
        cout << endl;
    }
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
