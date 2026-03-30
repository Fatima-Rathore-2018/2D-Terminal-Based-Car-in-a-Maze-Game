// i222610_Noor Fatima_SE-B_Data Structure Project.
// i222631_Fatima Rathore_SE-B_Data Structure Project.

#pragma once

#include "Queue.h"
#include "BinarySearchTree.h"
#include <chrono>
#include <ctime>
#include <fstream>
#include <sstream>
#include <string>
#include <thread>

using namespace chrono;

// Class representing vertice of the graph.
class GraphNode {
public:
    int NodeId;
    string Type;
    int Cost;
    int NumberOfEdges;

    GraphNode() {
        NodeId = 0;
        Type = "";
        Cost = 0;
        NumberOfEdges = 0;
    }
};

// Class representing node of the queue of Graph.
class QueueNodeGraph
{
public:
    GraphNode graphNode;
    QueueNodeGraph* next;

    QueueNodeGraph()
    {
        next = nullptr;
    }
};

// Class representing queue of Graph.
class QueueGraph
{
private:
    QueueNodeGraph* front;
    QueueNodeGraph* rear;
public:
    QueueGraph()
    {
        front = nullptr;
        rear = nullptr;
    }

    bool is_Empty()
    {
        if (front == nullptr)
        {
            return true;
        }
        else
        {
            return false;
        }
    }

    void Enqueue(int nodeId, string type, int cost)
    {
        QueueNodeGraph* temp = new QueueNodeGraph();
        temp->graphNode.NodeId = nodeId;
        temp->graphNode.Type = type;
        temp->graphNode.Cost = cost;
        temp->next = nullptr;

        if (is_Empty())
        {
            front = temp;
            rear = temp;
        }
        else
        {
            rear->next = temp;
            rear = rear->next;
        }
    }

    GraphNode* Dequeue()
    {
        if (is_Empty())
        {
            return nullptr;
        }

        QueueNodeGraph* temp = front;
        GraphNode* ToBeReturned = new GraphNode();
        if (front == rear)
        {
            front = nullptr;
            rear = nullptr;
        }
        else
        {
            front = front->next;
        }

        *ToBeReturned = temp->graphNode;
        delete temp;

        return ToBeReturned;
    }
};

// Class representing node of List.
class Node {
public:
    GraphNode graphNode;
    Node* next; // Points to the next node in the list.

    Node() { next = nullptr; }
};

// Class representing List.
class List {

public:
    Node* head; // Node *head; // Pointer to the first Node of the list.
    List() { head = nullptr; }

    ~List() {
        Node* current = head;
        while (current != nullptr) {
            Node* temp = current;
            current = current->next;
            delete temp;
        }
    }

    void DisplayList() {
        Node* current = head;
        while (current != nullptr) {
            cout << current->graphNode.NodeId << " " << current->graphNode.Type << " "
                << current->graphNode.Cost << endl;
            current = current->next;
        }
    }

    void InsertAtEnd(int nodeId, string type, int cost) {
        Node* temp = new Node();
        temp->graphNode.NodeId = nodeId;
        temp->graphNode.Type = type;
        temp->graphNode.Cost = cost;
        temp->next = nullptr;

        if (head == nullptr) // List is empty
        {
            head = temp; // First and Last Node is the same.
        }
        else {
            Node* last = head;
            while (last->next != nullptr) {
                last = last->next;
            }

            if (head == nullptr) {
                head = temp;
            }
            else {
                last->next = temp;
            }
            last = temp;

        }
    }
};

// Class representing the Graph.
class Graph {
private:
    int AdjacencyMatrix[25][25]; // 2D array representing the adjacency matrix of a 5x5 grid.
    List NodesList; // List containing 25 vertices of the graph.

    const int rows = 25;
    const int columns = 25;

    const int mazeRows = 5;
    const int mazeColumns = 5;

    int regularVertices; // Counter for number of regular vertices traversed by player.
    int powerUpVertices; // Counter for number of power ups traversed by player.
    int obstacleNodes; // Counter for number of obstacle vertices traversed by player.

    int timeTaken; // Time taken for the player to complete the game.

    string playerName;
    int score;

    Tree BinarySearchTree_Score; // BST to store the scores of players.

public:
    // Default construstor.
    Graph() : BinarySearchTree_Score() {
        for (int i = 0; i < rows; i++) {
            for (int j = 0; j < columns; j++) {
                AdjacencyMatrix[i][j] = 0;
            }
        }
        regularVertices = powerUpVertices = obstacleNodes = timeTaken = score = 0;
        playerName = "";
    }

    // Function to add vertices to the list of graph vertices.
    void AddNode(int nodeId, string type, int cost) {
        NodesList.InsertAtEnd(nodeId, type, cost);
    }

    // Function to display the list of graph vertices.
    void DisplayListofNodes() { NodesList.DisplayList(); }

    // Function to check if the values lie within the bounds of the grid.
    bool isNodeValid(int x, int y) {
        return (x >= 0 && x < mazeRows&& y >= 0 && y < mazeColumns);
    }

    // Function to add connections between vertices.
    void AdjacencyMatrixConnections() {
        for (int i = 0; i < mazeRows; i++) {
            for (int j = 0; j < mazeColumns; j++) {
                AddEdge(i, j);
            }
        }
    }

    // Function to add random edges of each vertex.
    void AddEdge(int i, int j) {
        int NumberofConnections = 0; // Counter for number of connections.

        int currentNodeIndex = i * mazeColumns + j; // Vertex in the 5x5 grid that corresponds to the 25x25 adjacency matrix.

        // Number of connections are updated.
        Node* temp = NodesList.head;
        while (temp != nullptr) {
            if (currentNodeIndex == temp->graphNode.NodeId) {
                NumberofConnections = temp->graphNode.NumberOfEdges;
                break;
            }
            temp = temp->next;
        }

        int MaxConnections;

        // Maximum number of connections for corner vertices.
        if ((i == 0 || i == mazeRows - 1) && (j == 0 || j == mazeColumns - 1)) {
            MaxConnections = 2;
        }
        // Maximum number of connections for boundary vertices (excluding corner vertices).
        else if (i == 0 || i == mazeRows - 1 || j == 0 || j == mazeColumns - 1) {
            MaxConnections = 3;
        }
        // Maximum number of connections for all other vertices.
        else {
            MaxConnections = 3;
        }

        // The loop continues as long the number of connections are less than maximum connections.
        while (NumberofConnections < MaxConnections) {
            int randomDirection = rand() % 4;
            int newValueOfI = i;
            int newValueOfJ = j;

            if (randomDirection == 0 && i > 0) { // Connection Up.
                newValueOfI = i - 1;
            }
            else if (randomDirection == 1 && i < mazeRows - 1) { // Connection Down.
                newValueOfI = i + 1;
            }
            else if (randomDirection == 2 && j > 0) { // Connection Left.
                newValueOfJ = j - 1;
            }
            else if (randomDirection == 3 && j < mazeColumns - 1) { // Connection Right.
                newValueOfJ = j + 1;
            }

            // If connections is valid and no connection previously exists, then new connection is formed and NumberOfEdges is updated.
            if (isNodeValid(newValueOfI, newValueOfJ)) {
                int neighbourNodeIndex = newValueOfI * mazeColumns + newValueOfJ;

                if (AdjacencyMatrix[currentNodeIndex][neighbourNodeIndex] == 0) {
                    AdjacencyMatrix[currentNodeIndex][neighbourNodeIndex] = 1;
                    AdjacencyMatrix[neighbourNodeIndex][currentNodeIndex] = 1;

                    temp = NodesList.head;
                    while (temp != nullptr) {
                        if (currentNodeIndex == temp->graphNode.NodeId ||
                            neighbourNodeIndex == temp->graphNode.NodeId) {
                            temp->graphNode.NumberOfEdges++;
                        }
                        temp = temp->next;
                    }

                    NumberofConnections++;
                }
            }
        }
    }

    // Function to print just the connections between the vertices.
    void printMaze() {
        Node* current = NodesList.head;
        while (current != nullptr) {
            cout << current->graphNode.NodeId << "          "
                << current->graphNode.NumberOfEdges << endl;
            current = current->next;
        }

        for (int i = 0; i < mazeRows; i++) {
            for (int j = 0; j < mazeColumns; j++) {
                int Vertex = i * mazeRows + j + 1;
                if (Vertex < 9) {
                    cout << i * mazeRows + j << "  ";
                }
                else {
                    cout << i * mazeRows + j << " ";
                }
                if (j < mazeColumns - 1) {
                    int newI = i * mazeRows + j;
                    int newJ = i * mazeColumns + j + 1;
                    if (AdjacencyMatrix[newI][newJ] == 1) {
                        cout << "----";
                    }
                    else {
                        cout << "    ";
                    }
                }
            }
            cout << endl;
            if (i < mazeRows - 1) {
                for (int j = 0; j < mazeColumns; j++) {
                    int newI = i * mazeRows + j;
                    int newJ = (i + 1) * mazeColumns + j;
                    if (AdjacencyMatrix[newI][newJ] == 1) {
                        cout << "|      ";
                    }
                    else {
                        cout << "       ";
                    }
                }
                cout << endl;
            }
        }
    }

    // Function to print the maze for automatic mode.
    void printMaze1(const int* shortestpath, int pathLength, int StartNodeId, int EndNodeId)
    {
        int* shortestPath = new int[pathLength];
        Sleep(1000);

        // Reverses the array to store the traversed vertices in the correct order.
        for (int x = pathLength - 1, y = 0; x >= 0; x--, y++) {
            shortestPath[y] = shortestpath[x];
        }

        // Displaying the traversed vertives.
        for (int i = 0; i < pathLength; i++)
        {
            cout << shortestPath[i] << "    " << endl;
        }

        HANDLE h = GetStdHandle(STD_OUTPUT_HANDLE);
        Node* current = NodesList.head;

        // A 5x5 2D matrix to help highlight the traversed vertices.
        char displayGrid[5][5];

        for (int i = 0; i < mazeRows; i++)
        {
            for (int j = 0; j < mazeColumns; j++)
            {
                displayGrid[i][j] = ' ';
            }
        }

        bool paused = false;
        for (int k = 0; k < pathLength; k++)
        {
            // The following statements are used to pause/resume the game.
            if (_kbhit()) // If a key is pressesd.
            {
                // The key's ASCII value is stored in 'pause' variable.
                char pause = _getch();

                // If ASCII is 32 (SPACE bar is presses), game is paused.
                if (pause == 32)
                {
                    paused = !paused;

                    if (paused) {
                        cout << "Game Paused. Press any key to resume..." << endl;
                    }
                    else {
                        cout << "Game Resumed." << endl;
                    }

                    // If game is paused and any key is pressed, the game resumes.
                    if (paused)
                        while (!_kbhit()) {}
                    else
                        _getch();
                }
            }

            // Calculate the corresponding positions for the traversed vertices and adding $ to highlight those vertices.
            int Vertex = shortestPath[k] % mazeColumns;
            int i = shortestPath[k] / mazeColumns;

            displayGrid[i][Vertex] = '$';

            // Print the updated grid.
            system("CLS");
            for (int i = 0; i < mazeRows; i++)
            {
                for (int j = 0; j < mazeColumns; j++)
                {
                    if (displayGrid[i][j] == '$')
                    {
                        SetConsoleTextAttribute(h, 14);
                        cout << "$ ";
                    }
                    else
                    {
                        current = NodesList.head;
                        while (current != nullptr)
                        {
                            if (current->graphNode.NodeId == i * mazeColumns + j)
                            {

                                if (current->graphNode.NodeId == StartNodeId)
                                {
                                    SetConsoleTextAttribute(h, 2);
                                    cout << "S ";
                                    break;
                                }

                                if (current->graphNode.NodeId == EndNodeId)
                                {
                                    SetConsoleTextAttribute(h, 2);
                                    cout << "E ";
                                    break;
                                }

                                if (current->graphNode.NumberOfEdges == 2 || current->graphNode.NumberOfEdges == 3)
                                {
                                    SetConsoleTextAttribute(h, 11);
                                    cout << "+ ";
                                }
                                else
                                {
                                    SetConsoleTextAttribute(h, 13);
                                    cout << "o ";
                                }
                                break;
                            }
                            current = current->next;
                        }
                    }

                    if (j < mazeColumns - 1)
                    {
                        int newI = i * mazeColumns + j;
                        int newJ = i * mazeColumns + j + 1;
                        if (AdjacencyMatrix[newI][newJ] == 1)
                        {
                            SetConsoleTextAttribute(h, 7);
                            cout << "----";
                        }
                        else
                        {
                            cout << "    ";
                        }
                    }
                }
                cout << endl;

                if (i < mazeRows - 1)
                {
                    for (int j = 0; j < mazeColumns; j++)
                    {
                        int newI = i * mazeColumns + j;
                        int newJ = (i + 1) * mazeColumns + j;
                        if (AdjacencyMatrix[newI][newJ] == 1)
                        {
                            SetConsoleTextAttribute(h, 7);
                            cout << "|     ";
                        }
                        else
                        {
                            cout << "      ";
                        }
                    }
                    cout << endl;
                }
            }

            SetConsoleTextAttribute(h, 14);
            cout << endl << endl;
            cout << "Path Length is : " << pathLength - 1 << endl;
            cout << "Shortest Path taken is represented by: $" << endl;
            Sleep(1000); // for adding delay.

        }
        delete[] shortestPath;

    }

    void DijkstraAlgorithm(int startNodeId, int endNodeId) {
        system("CLS");

        // Initializing arrays to store distances, visited nodes and previous vertices.
        int distances[25];
        bool visited[25];
        int previousVertice[25]; // Array to store previousVertice for each node

        for (int i = 0; i < rows; i++) {
            distances[i] = INT_MAX; // Set the distances to infinity.
            visited[i] = false; // Set all vertices as unvisited.
            previousVertice[i] = -1; // Initialize previousVertice to -1
        }

        distances[startNodeId] = 0; // Distance to the starting node is set to zero.

        // Create a queue.
        SimpleQueue q(rows);
        q.enqueue(startNodeId); // Enqueue the starting vertice.

        // Dijkstra's algorithm: 
        while (!q.isEmpty() && !visited[endNodeId]) {
            int u = q.dequeue();
            visited[u] = true;

            // Explore the neighbours of the current vertice.
            for (int v = 0; v < rows; v++) {

                // Check if v is not visited, there exists an edge and a shorter path is found.
                if (!visited[v] && AdjacencyMatrix[u][v] != 0 && distances[u] != INT_MAX &&
                    distances[u] + AdjacencyMatrix[u][v] < distances[v]) {

                    // Update the distance and enqueue the neighbour vertice.
                    distances[v] = distances[u] + AdjacencyMatrix[u][v];
                    previousVertice[v] = u;
                    q.enqueue(v);
                }
            }
        }

        // Initialize variables to store the traversed path.
        int size = 25;
        int node = endNodeId;
        int pathIndex = size - 1;

        // Store the shortest path length.
        int shortestPath = distances[endNodeId];

        // Initialize the dynamic array.
        int* traversedPaths = new int[25];
        for (int x = 0; x < 25; x++) {
            traversedPaths[x] = -1;
        }

        int traversedPathsIndex = 0;

        // Traverse the path from the end node to start node and store it in the array.
        node = endNodeId;
        while (node != -1) {
            traversedPaths[traversedPathsIndex] = node;
            traversedPathsIndex = traversedPathsIndex + 1;
            node = previousVertice[node];
        }

        /* cout << "Individual steps from " << startNodeId << " to " << endNodeId << ":" << endl;

         for (int i = traversedPathsIndex - 1; i > 0; i--) {
             cout << traversedPaths[i] << " to " << traversedPaths[i - 1] << ": " << AdjacencyMatrix[traversedPaths[i]][traversedPaths[i - 1]] << endl;
         }*/

         /* Sleep(1000);*/

          // Call function to print the maze with the highlighted shortest path.
        printMaze1(traversedPaths, shortestPath + 1, startNodeId, endNodeId);

        delete[] traversedPaths;
    }

    // Function displaying game instructions for manual mode.
    void Instructions()
    {
        cout << "---------- GAME INSTRUCTIONS ----------" << endl;
        HANDLE h = GetStdHandle(STD_OUTPUT_HANDLE);
        SetConsoleTextAttribute(h, 1);
        cout << "Car is represented by : C" << endl;
        SetConsoleTextAttribute(h, 2);
        cout << "End Point is represented by : E" << endl;
        SetConsoleTextAttribute(h, 13);
        cout << "Regular Nodes are represented by : o" << endl;
        SetConsoleTextAttribute(h, 11);
        cout << "Turns are represented by : +" << endl;
        SetConsoleTextAttribute(h, 4);
        cout << "Obstacles are represented by : #" << endl;
        SetConsoleTextAttribute(h, 14);
        cout << "Power Ups are represented by : *" << endl;
        SetConsoleTextAttribute(h, 7);
        cout << "Horizontal Paths are represented by : ----" << endl;
        cout << "Vertical Paths are reprsented by: |" << endl;
        cout << "Press SPACE to Pause" << endl;
        cout << "Press ESC to Resume" << endl;
        cout << endl << "If, at any time, you want to view instructions, press 'i' and game will be paused. Press ESC key to resume." << endl;

    }

    // Function that starts the manual mode of the game.
    void startGame() {

        system("CLS");

        Instructions();

        // The previous player's name and score is read from the file and displayed.
        ofstream write;
        write.open("Scores.txt", ios::app);
        write.close();

        ifstream read("Scores.txt");

        if (!read.is_open()) {
            cout << "Error opening file." << endl;
            return;
        }

        string line = "";
        string PreviousPlayer = "";

        while (getline(read, line)) {
            PreviousPlayer = line;
        }

        read.close();

        if (!PreviousPlayer.empty())
        {
            cout << endl << "Previous Player: " << PreviousPlayer << endl << endl;
        }

        // Player is prompted to enter their name.
        cout << "Enter your name: ";
        string name = "";
        cin.ignore();
        getline(cin, name);
        playerName = name;

        // Player can view leaderboard.
        cout << "Do you want to view the leaderboard? (y/n): ";
        char option = '\0';
        cin >> option;
        while (option != 'y' && option != 'n')
        {
            cout << "Invalid Input" << endl;
            cout << "Do you want to view the leaderboard? (y/n): ";
            cin >> option;
        }

        // Stores names and scores in a binary search tree.
        LeaderBoardBinarySearchTree();

        // Player will be able to view top three scores.
        if (option == 'y') {
            HANDLE h = GetStdHandle(STD_OUTPUT_HANDLE);
            SetConsoleTextAttribute(h, 14);
            cout << "LEADER BOARD" << endl;
            BinarySearchTree_Score.showTopScores(3);
            Sleep(5000);
        }

        MoveCar();
    }

    // Function to move the car using arrow keys.
    void MoveCar() {

        int currentPositionOfCar = 0; // Zero is the starting node.

        auto start = high_resolution_clock::now(); // Start measuring the time when the game starts.

        bool gameIsPaused = false;

        while (true) {
            system("CLS");

            printMazeWithCar(currentPositionOfCar);

            if (gameIsPaused == false) {
                char move = _getch();

                switch (move) {
                case 'q':
                    return;
                case 72: // Car will move up.
                    currentPositionOfCar = Move("up", currentPositionOfCar);
                    // Game will end when the ending vertice is reached.+
                    if (currentPositionOfCar == 24) {
                        system("CLS");

                        printMazeWithCar(currentPositionOfCar);
                        cout << "Game Ended." << endl;
                        calculateScore();
                        return;
                    }
                    break;
                case 80: // Car will move down.
                    currentPositionOfCar = Move("down", currentPositionOfCar);
                    // Game will end when the ending vertice is reached.
                    if (currentPositionOfCar == 24) {
                        system("CLS");

                        printMazeWithCar(currentPositionOfCar);
                        cout << "Game Ended." << endl;
                        calculateScore();
                        return;
                    }
                    break;
                case 75:  // Car will move to the left.
                    currentPositionOfCar = Move("left", currentPositionOfCar);
                    // Game will end when the ending vertice is reached.
                    if (currentPositionOfCar == 24) {
                        system("CLS");

                        printMazeWithCar(currentPositionOfCar);
                        cout << "Game Ended." << endl;
                        calculateScore();
                        return;
                    }
                    break;
                case 77:  // Car will move to the right.
                    currentPositionOfCar = Move("right", currentPositionOfCar);
                    // Game will end when the ending vertice is reached.
                    if (currentPositionOfCar == 24) {
                        system("CLS");

                        printMazeWithCar(currentPositionOfCar);
                        cout << "Game Ended." << endl;
                        calculateScore();
                        return;
                    }
                    break;
                case 32: // Game will pause.
                    cout << "Game is PAUSED. Press ESC key to resume." << endl;
                    gameIsPaused = true;
                    break;
                case 105: // Instructions are displayed and the game is paused.
                    system("CLS");
                    Instructions();
                    Sleep(5000);
                    gameIsPaused = true;
                    cout << endl << "Press ESC to resume." << endl;
                    break;
                }
            }
            // Game is resumed.
            else {
                char resumeGame = _getch();
                if (resumeGame == 27) {
                    cout << "Game RESUMED." << endl;
                    gameIsPaused = false;
                }
            }

            Sleep(200);
        }

        auto stop = high_resolution_clock::now(); //Stops measuring the time for execution of the game.

        auto duration = duration_cast<microseconds>(stop - start); //Calculates the duration for execution of the game and coverting it into microseconds.

        cout << "Game Duration: " << duration.count() << endl;
        timeTaken = duration.count();
    }

    // Function to print the grid with the car. This function is called repeatedly to print updated position of th car. 
    void printMazeWithCar(int positionOfCar)
    {
        HANDLE h = GetStdHandle(STD_OUTPUT_HANDLE);
        Node* current = NodesList.head;
        while (current != nullptr)
        {
            current = current->next;
        }

        for (int i = 0; i < mazeRows; i++)
        {
            for (int j = 0; j < mazeColumns; j++)
            {
                int Vertex = i * mazeRows + j;
                current = NodesList.head;
                while (current != nullptr)
                {
                    if (current->graphNode.NodeId == Vertex)
                    {
                        if (Vertex == positionOfCar)
                        {
                            SetConsoleTextAttribute(h, 1);
                            cout << "C ";
                        }
                        else if (Vertex == mazeColumns * mazeColumns - 1)
                        {
                            SetConsoleTextAttribute(h, 2);
                            cout << "E ";
                            break;
                        }
                        else if (current->graphNode.Type == "Regular")
                        {
                            if (current->graphNode.NumberOfEdges == 2 || current->graphNode.NumberOfEdges == 3)
                            {
                                SetConsoleTextAttribute(h, 11);
                                cout << "+ ";
                            }
                            else
                            {
                                SetConsoleTextAttribute(h, 13);
                                cout << "o ";
                            }
                            break;
                        }
                        else if (current->graphNode.Type == "Power-Up")
                        {
                            SetConsoleTextAttribute(h, 14);
                            cout << "* ";
                            break;
                        }
                        else if (current->graphNode.Type == "Obstacles")
                        {
                            SetConsoleTextAttribute(h, 4);
                            cout << "# ";
                            break;
                        }
                    }
                    current = current->next;
                }

                if (j < mazeColumns - 1)
                {
                    int newI = i * mazeRows + j;
                    int newJ = i * mazeColumns + j + 1;
                    if (AdjacencyMatrix[newI][newJ] == 1)
                    {
                        SetConsoleTextAttribute(h, 7);
                        cout << "----";
                    }
                    else
                    {
                        SetConsoleTextAttribute(h, 7);
                        cout << "    ";
                    }
                }
            }
            cout << endl;
            if (i < mazeRows - 1)
            {
                for (int j = 0; j < mazeColumns; j++)
                {
                    int newI = i * mazeRows + j;
                    int newJ = (i + 1) * mazeColumns + j;
                    if (AdjacencyMatrix[newI][newJ] == 1)
                    {
                        SetConsoleTextAttribute(h, 7);
                        cout << "|     ";
                    }
                    else
                    {
                        SetConsoleTextAttribute(h, 7);
                        cout << "      ";
                    }
                }
                cout << endl;
            }
        }
        SetConsoleTextAttribute(h, 7);
        cout << "Current position: " << positionOfCar << endl;
    }

    // Function to check the type of vertex.
    int checkVerticeType(int carPosition) {
        Node* current = NodesList.head;
        while (current != nullptr) {
            if (current->graphNode.NodeId == carPosition) {
                if (current->graphNode.Type == "Obstacles") {
                    return 3;
                }
                if (current->graphNode.Type == "Power-Up") {
                    return 2;
                }
                if (current->graphNode.Type == "Regular") {
                    return 1;
                }
            }
            current = current->next;
        }
    }

    // Function to write player name and score in the txt file.
    void WriteScoreToFile()
    {
        ofstream write;
        write.open("Scores.txt", ios::app);

        if (!write.is_open())
        {
            cout << "Error in opening file." << endl;
        }

        write << playerName << "," << score << endl;

        write.close();
    }

    // Function that stores the contents of the file in BST.
    void LeaderBoardBinarySearchTree()
    {
        ifstream ReadFile;
        ReadFile.open("Scores.txt");

        if (!ReadFile.is_open())
        {
            cout << "Error in opening file." << endl;
            return;
        }

        string line = "";
        string Name = "";
        string Score = "";
        stringstream ss;

        while (getline(ReadFile, line))
        {
            ss.str(line);

            getline(ss, Name, ',');
            getline(ss, Score, ',');

            int Score_Integer = stoi(Score);
            BinarySearchTree_Score.insertNode(Name, Score_Integer);

            ss.clear();
        }

        ReadFile.close();
    }

    // Funciton that calculates the time multiplier.
    int timeMultiplierFunction(int time) {
        int timeMultiplier = 1.0 - static_cast<int>(timeTaken) / 1000000;
        return timeMultiplier;
    }

    // Function to calculate score using every type of vertex and time.
    void calculateScore() {
        int powerUpMultiplier = 2;
        int timeMultiplier = timeMultiplierFunction(timeTaken);
        score += (regularVertices + powerUpVertices - obstacleNodes) * powerUpMultiplier * timeMultiplier;
        cout << "Score : " << score << endl;

        WriteScoreToFile();
    }

    // Function to update the car position.
    int Move(const string& direction, int currentPositionOfCar) {

        // Calculating the coordinates of adjacency matrix using the current position of the car in the 5x5 grid.
        int i = currentPositionOfCar / mazeColumns;
        int j = currentPositionOfCar % mazeColumns;

        // Car is moved up.
        if (direction == "up" && i > 0 && AdjacencyMatrix[currentPositionOfCar][currentPositionOfCar - mazeColumns] == 1) {
            currentPositionOfCar -= mazeColumns;

            // Data members counting each type of vertex are incremented each time it is encountered.
            if (checkVerticeType(currentPositionOfCar) == 3) {
                obstacleNodes++;
            }
            else if (checkVerticeType(currentPositionOfCar) == 2) {
                powerUpVertices++;
            }
            else if (checkVerticeType(currentPositionOfCar) == 1) {
                regularVertices++;
            }
        }
        // Car is moved down.
        else if (direction == "down" && i < mazeRows - 1 && AdjacencyMatrix[currentPositionOfCar][currentPositionOfCar + mazeColumns] == 1) {
            currentPositionOfCar += mazeColumns;

            // Data members counting each type of vertex are incremented each time it is encountered.
            if (checkVerticeType(currentPositionOfCar) == 3) {
                obstacleNodes++;
            }
            else if (checkVerticeType(currentPositionOfCar) == 2) {
                powerUpVertices++;
            }
            else if (checkVerticeType(currentPositionOfCar) == 1) {
                regularVertices++;
            }
        }
        // Car is moved to the left.
        else if (direction == "left" && j > 0 && AdjacencyMatrix[currentPositionOfCar][currentPositionOfCar - 1] == 1) {
            currentPositionOfCar -= 1;

            // Data members counting each type of vertex are incremented each time it is encountered.
            if (checkVerticeType(currentPositionOfCar) == 3) {
                obstacleNodes++;
            }
            else if (checkVerticeType(currentPositionOfCar) == 2) {
                powerUpVertices++;
            }
            else if (checkVerticeType(currentPositionOfCar) == 1) {
                regularVertices++;
            }
        }
        // Car is moved to the right.
        else if (direction == "right" && j < mazeColumns - 1 && AdjacencyMatrix[currentPositionOfCar][currentPositionOfCar + 1] == 1) {
            currentPositionOfCar += 1;

            // Data members counting each type of vertex are incremented each time it is encountered.
            if (checkVerticeType(currentPositionOfCar) == 3) {
                obstacleNodes++;
            }
            else if (checkVerticeType(currentPositionOfCar) == 2) {
                powerUpVertices++;
            }
            else if (checkVerticeType(currentPositionOfCar) == 1) {
                regularVertices++;
            }
        }

        return currentPositionOfCar;
    }

    ~Graph() {}
};