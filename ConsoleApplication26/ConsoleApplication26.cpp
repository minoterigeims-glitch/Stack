

#include <iostream>
#include <string>

class Stack
{
private:
	struct Node
	{
		char bracket;
		Node* next;
	
	};
	Node* topNode = nullptr;
public:
	void push(char bracket)
	{
		Node* newNode = new Node();
		newNode->bracket = bracket;
		newNode->next = topNode;
		topNode = newNode;
	}
	void pop()
	{
		if (topNode != nullptr)
		{
			Node* temp = topNode;
			topNode = topNode->next;
			delete temp;
		}
	}
	bool isEmpty()
	{
		return topNode == nullptr;
	}
	char peek()
	{
		if (topNode != nullptr)
		{
			return topNode->bracket;
		}
		else
		{
			return '\0'; 
		}
	}
	~Stack() {
		while (!isEmpty()) {
			pop();
		}
	}
	
};

bool isMatchingPair(char opening, char closing)
{
	return (opening == '(' && closing == ')') ||
		(opening == '{' && closing == '}') ||
		(opening == '[' && closing == ']');
}


int main()
{
	std::string expression;

	std::cout << "=== Bracket Checker ===\n"
		<< "End your expression with a semicolon (;).\n"
		<< "> ";

	std::getline(std::cin, expression, ';');

	Stack stack;

	for (std::string::size_type i = 0; i < expression.size();i++) {
		char symbol = expression[i];

		if (symbol == '(' || symbol == '[' || symbol == '{') {
			stack.push(symbol);
		}
		else if (symbol == ')' || symbol == ']' || symbol == '}') {
			if (stack.isEmpty() || !isMatchingPair(stack.peek(), symbol)) {
				std::cout << "\nBracket error at position " << i + 1 << ".\n"<< expression.substr(0, i + 1) << '\n';
				return 0;
			}
			stack.pop();
		}

	}
	if (stack.isEmpty()) {
		std::cout << "\nBrackets are balanced.\n";
	}
	else {
		std::cout << "\nMissing closing bracket(s) at the end.\n"<< expression << '\n';
	}
}


