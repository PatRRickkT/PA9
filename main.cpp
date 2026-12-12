#include <iostream>
#include <exception>
#include "Run.hpp"

int main()
{
	try
	{
		run();
	}
	catch (const std::exception& e)
	{
		std::cerr << "Crash: " << e.what() << "\n";
		std::cin.get(); 
	}
	return 0;
}