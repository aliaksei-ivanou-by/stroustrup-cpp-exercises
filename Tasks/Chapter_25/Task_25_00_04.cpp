#include <iostream>

void print_range()
{
	unsigned char max = 160;
	for (int i = 0; i < max; ++i) // signed char cannot reach 160
	{
		std::cout << int(i) << '\n';
	}
}

int main()
try
{
	print_range();
}
catch (const std::exception& e)
{
	std::cout << "Exception occured: " << e.what() << '\n';
	return 1;
}
catch (...)
{
	return 2;
}