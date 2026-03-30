// i222610_Noor Fatima_SE-B_Data Structure Project.
// i222631_Fatima Rathore_SE-B_Data Structure Project.

#include <cstdlib>
#include <ctime>
#include <iostream>
#include <conio.h>
#include <windows.h>
#include <chrono>
#include <fstream>
using namespace std;

#include "Header.h"
#include "Queue.h"

int main()
{
	//
	srand(time(0));
	//Number of Vertices in the graph as fixed to 25. 
    const int NumberofVertices = 25;

	while (1)
	{
		int choice = 0;
		HANDLE h = GetStdHandle(STD_OUTPUT_HANDLE);
		SetConsoleTextAttribute(h, 7);
		cout << "WELCOME TO MAZE CAR GAME" << endl;
		cout << "Press 1 : For Automatic Mode." << endl;
		cout << "Press 2 : For Manual Mode." << endl;
		cout << "Press 3 : For Exiting The Game." << endl;
		cin >> choice;

		//Validating the user input.
		while (choice != 1 && choice != 2 && choice != 3)
		{
			cout << "INVALID INPUT. KINDLY CHOOSE FROM THE OPTIONS PROVIDED BELOW." << endl;
			cout << "Press 1 : For Automatic Mode." << endl;
			cout << "Press 2 : For Manual Mode." << endl;
			cout << "Press 3 : For Exiting The Game." << endl;
			cin >> choice;
		}

		switch (choice)
		{
		case 1: {	//Case 1 is for Automatic Mode of the game.
					cout << "YOU'VE ENTERED AUTOMATIC MODE." << endl;
					int startNodeId = 0;
					int endNodeId = 0;

					//Get the Start Node and End Node from the user and validate these values.
					cout << "YOU CAN ENTER VALUES FROM 0 TO 24." << endl;
					cout << "Enter the Start Node: ";
					cin >> startNodeId;

					while (startNodeId < 0 || startNodeId > 24)
					{
						cout << "YOU CAN ENTER VALUES FROM 0 TO 24." << endl;
						cout << "Enter the Start Node: ";
						cin >> startNodeId;
					}


					cout << "YOU CAN ENTER VALUES FROM 0 TO 24." << endl;
					cout << "Enter the End Node: ";
					cin >> endNodeId;

					while (endNodeId < 0 || endNodeId > 24)
					{
						cout << "YOU CAN ENTER VALUES FROM 0 TO 24." << endl;
						cout << "Enter the End Node: ";
						cin >> endNodeId;
					}

					Graph Grid_AutomaticMode;

					//Number of nodes other than the regular nodes.
					const int NumberOfIrregularNodes = 10;
					QueueGraph Obstacles_AutomaticMode;
					QueueGraph PowerUp;

					//Populate the respective queues of obstacles and power-ups.
					for (int i = 0; i < NumberOfIrregularNodes; i++)
					{
						Obstacles_AutomaticMode.Enqueue(i, "Obstacles", -5);
						PowerUp.Enqueue(i, "Power-Up", 2);
					}

					//Populate the maze randomly by using regular nodes and dequeueing obstacles and power-ups.
					for (int i = 0; i < NumberofVertices; i++)
					{
						int randomNum = rand() % 5;
						if (randomNum == 0 || randomNum == 1 || randomNum == 2) {
							Grid_AutomaticMode.AddNode(i, "Regular", 1);
						}
						if (randomNum == 3) {
							GraphNode* ToBeAdded = Obstacles_AutomaticMode.Dequeue();
							ToBeAdded->NodeId = i;
							Grid_AutomaticMode.AddNode(ToBeAdded->NodeId, ToBeAdded->Type, ToBeAdded->Cost);
						}
						if (randomNum == 4) {
							GraphNode* ToBeAdded = PowerUp.Dequeue();
							ToBeAdded->NodeId = i;
							Grid_AutomaticMode.AddNode(ToBeAdded->NodeId, ToBeAdded->Type, ToBeAdded->Cost);
						}
					}

					//Generate the correspoding Adjacency Matrix.
					Grid_AutomaticMode.AdjacencyMatrixConnections();
					//Find the Shortest Path from Start to End Node.
					Grid_AutomaticMode.DijkstraAlgorithm(startNodeId, endNodeId);
					break;
				}
		case 2: {	
					//Case 2 is for the Manual Mode of the game.
					cout << "YOU'VE ENTERED MANUAL MODE." << endl;
					Graph Grid_ManualMode;

					//Number of nodes other than the regular nodes.
					const int NumberOfIrregularNodes = 10;
					QueueGraph Obstacles_ManualMode;
					QueueGraph PowerUp_ManualMode;

					//Populate the respective queues of obstacles and power-ups.
					for (int i = 0; i < NumberOfIrregularNodes; i++)
					{
						Obstacles_ManualMode.Enqueue(i, "Obstacles", -5);
						PowerUp_ManualMode.Enqueue(i, "Power-Up", 2);
					}

					//Populate the maze randomly by using regular nodes and dequeueing obstacles and power-ups.
					for (int i = 0; i < NumberofVertices; i++)
					{
						int randomNum = rand() % 5;
						if (randomNum == 0 || randomNum == 1 || randomNum == 2) {
							Grid_ManualMode.AddNode(i, "Regular", 1);
						}
						if (randomNum == 3) {
							GraphNode* ToBeAdded = Obstacles_ManualMode.Dequeue();
							ToBeAdded->NodeId = i;
							Grid_ManualMode.AddNode(ToBeAdded->NodeId, ToBeAdded->Type, ToBeAdded->Cost);
						}
						if (randomNum == 4) {
							GraphNode* ToBeAdded = PowerUp_ManualMode.Dequeue();
							ToBeAdded->NodeId = i;
							Grid_ManualMode.AddNode(ToBeAdded->NodeId, ToBeAdded->Type, ToBeAdded->Cost);
						}
					}

					//Generate the correspoding Adjacency Matrix.
					Grid_ManualMode.AdjacencyMatrixConnections();
					//Sarting the Manual Mode of the game.
					Grid_ManualMode.startGame();
					break;
				}
		case 3: {
					//Case 3 is for exiting the game.
					cout << "YOU ARE EXITING THE GAME." << endl;
					exit(0);
					break;
				}
		}
	}


	return 0;
};