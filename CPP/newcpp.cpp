#include <iostream>
#include <vector>

int maein()
{

	std::cout << "Hello pick a demonstration" << std::endl;

	return 0;

}

int not_so_main()

// static_cast<data_type>(value/variable)

{
	int x = 1, y = 2;

	float z;

	//z = static_cast<int>(x) / y; // converts to int
	//z = static_cast<double>(x) / y; // double
	//z = static_cast<float>(x) / y; // float 

	z = static_cast<float>(x) / y; // double

	double a = 1.2, b = 1.5;

	std::cout << (a / b) << std::endl;


	//std::cout << z << std::endl;

	std::cin.ignore();
	std::cin.get();

	return 0;
}

void maeien() 
{
	char ch;

	std::cout << "Enter a character: \n";
	std::cin.get(ch);  // Reads a single character (including spaces!)

	std::cout << "You entered: " << ch << std::endl;

}
