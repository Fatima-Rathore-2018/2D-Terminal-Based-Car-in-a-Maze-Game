// i222610_Noor Fatima_SE-B_Data Structure Project.
// i222631_Fatima Rathore_SE-B_Data Structure Project.

#include "SinglyLinkedList.h"

//Structure that represents the Tree Node.
struct TreeNode {
	SinglyLinkedList<string>* name;
	int score;
	TreeNode* left;
	TreeNode* right;

	TreeNode() {
		score = 0;
		left = right = nullptr;
		name = new SinglyLinkedList<string>();
	}

	TreeNode(string name, int score) {
		this->score = score;
		this->name = new SinglyLinkedList<string>();
		this->name->InsertAtEnd(name);
		right = left = nullptr;
	}
};

//Structure that represents the Queue Node.
struct QueueNode {
	TreeNode* data;
	QueueNode* next;

	QueueNode() {
		data = 0;
		next = nullptr;
	}
};

//Class representing Queue.
class Queue {
private:
	QueueNode* rear;
	int numberOfNodesInQueue;

public:
	QueueNode* front;

	Queue() {
		front = nullptr;
		rear = nullptr;
		numberOfNodesInQueue = 0;
	}

	// Function to enqueue an element at the rear of the queue
	void enqueue(TreeNode* value) {
		QueueNode* newNode = new QueueNode;
		newNode->data = value;
		newNode->next = nullptr;

		if (isEmpty()) {
			front = newNode;
			rear = newNode;
		}
		else {
			rear->next = newNode;
			rear = newNode;
		}
		numberOfNodesInQueue++;
	}

	// Function to dequeue an element from the front of the queue
	TreeNode* dequeue() {
		TreeNode* deletedNode = nullptr;
		if (isEmpty()) {
			cout << "Queue is empty. Cannot dequeue." << endl;
		}
		else {
			deletedNode = front->data;
			QueueNode* temp = front;
			front = front->next;
			delete temp;
			numberOfNodesInQueue--;
			if (isEmpty()) {
				rear = nullptr;
			}
		}

		return deletedNode;
	}

	// Function to check if the queue is empty
	bool isEmpty() { return front == nullptr; }

	// Function to get the front element of the queue
	TreeNode* getFront() {
		if (isEmpty()) {
			cout << "Queue is empty. Cannot get front element." << endl;
			return nullptr; // or throw an exception
		}
		return front->data;
	}


	// Function to clear the queue
	void clear() {
		while (!isEmpty()) {
			dequeue();
		}
	}

	// Function to display the elements of the queue
	void display() {
		QueueNode* iterator = front;
		while (iterator != nullptr) {
			cout << iterator->data << "  ";
			iterator = iterator->next;
		}
		cout << endl;
	}
};

//Class reprsenting the Binary Search Tree which stores the player name and score in each node.
class Tree {
private:
	TreeNode* root;

	//Function for Breadth First Traversal.
	void breadth_first_traversal(TreeNode* root) {
		Queue q;
		if (!root) {
			return;
		}

		q.enqueue(root);

		while (!q.isEmpty()) {
			TreeNode* node = q.getFront();
			node->name->Display();
			cout << " - " << node->score << " ";
			q.dequeue();

			if (node->left != nullptr) {
				q.enqueue(node->left);
			}

			if (node->right != nullptr) {
				q.enqueue(node->right);
			}
		}
	}

	// Function to display top Scores
	void displayTopScores(TreeNode* node, int& numScores) {
		//If the current node us null or there are no more scores to display then the function is returned.
		if (node == nullptr || numScores == 0) {
			return;
		}

		//Recursively traverse the right subtree.
		displayTopScores(node->right, numScores);

		//Check if there are more scores to display.
		if (numScores > 0) {
			//Display the player's information.
			cout << "Player Name: ";
			node->name->Display();
			cout << ", Score: " << node->score << endl;
			numScores--;//Decrement the count of the remaining scores to display.
		}
		//Recursively traverse the left subtree.
		displayTopScores(node->left, numScores);
	}

	//Function for inorder traversal.
	void inorder(TreeNode* root)
	{
		if (!root)
		{
			return;
		}
		else
		{
			inorder(root->left);
			root->name->Display();
			cout << " - " << root->score << "	" << endl;
			inorder(root->right);
		}
	}


public:
	//Default Constructor.
	Tree() {
		root = nullptr;
	}

	void inorderTraversal() {
		inorder(root);
	}

	void BreadthFirstTraversalDisplay()
	{
		breadth_first_traversal(root);
	}

	void showTopScores(int numScores) {
		displayTopScores(root, numScores);
	}

	//Function to insert the new node to the binary search tree.
	bool insertNode(string name, int value)
	{
		//Creating a new tree node with the provided name and value (score).
		TreeNode* newNode = new TreeNode(name, value);
		newNode->left = nullptr;
		newNode->right = nullptr;

		//Check if the tree is empty, then set the newNode as the root.
		if (!root)
		{
			root = newNode;
		}
		else
		{
			//If the tree not empty traverse the tree to find the appropriate position to insert the newNode.
			TreeNode* temp = root;
			while (temp)
			{
				//If the score already exists in the tree add the name to the existing node's linked list of names - to not allow duplicates.
				if (temp->score == value) {
					temp->name->InsertAtEnd(name);
					delete newNode;
					return true;
				}
				else if (temp->score > value)
				{
					if (!temp->left)
					{
						temp->left = newNode;
						temp = newNode;
					}
					temp = temp->left;
				}

				else if (temp->score < value)
				{
					if (!temp->right)
					{
						temp->right = newNode;
						temp = newNode;
					}
					temp = temp->right;
				}
			}
		}
		return true;
	}

	//Function to delete the specified tree node.
	TreeNode* deleteNode(TreeNode* root, int score) {
		if (root == nullptr) {
			return root;
		}
		else if (root->score > score) {
			root->left = deleteNode(root->left, score);
		}
		else if (root->score < score) {
			root->right = deleteNode(root->right, score);
		}
		else {
			// Case 01: No child node.
			if (root->left == nullptr && root->right == nullptr) {
				root = nullptr;
			}
			// Case 02: One child node.
			else if (root->left == nullptr) {
				TreeNode* temp = root;
				root = root->right;
				delete temp;
			}
			else if (root->right == nullptr) {
				TreeNode* temp = root;
				root = root->left;
				delete temp;
			}
			else {
				TreeNode* temp = root->right;
				while (temp->left != nullptr) {
					temp = temp->left;
				}
				root->score = temp->score;
				root->right = deleteNode(root->right, temp->score);
			}
		}
	}
};