#include "iostream"
int main()
{
	std::cout<<"Please, enter 2 int numbers: \n";
	int a, b;
	if (!(std::cin >> a >> b)) return 1;
	const long long val1 = a, val2 = b;
	if (val1>val2)
	{
		std::cout<<"Max is val1 = "<<val1<<"\n";
		std::cout<<"Min is val2 = "<<val2<<"\n";
	}
	else
	{
		std::cout<<"Max is val2 = "<<val2<<"\n";
		std::cout<<"Min is val1 = "<<val1<<"\n";
	}
	std::cout<<"Sum val1 and val2 = "<<val1+val2<<"\n";
	std::cout<<"Difference val1 and val2 = "<<val1-val2<<"\n";
	std::cout<<"Multiplication val1 and val2 = "<<val1*val2<<"\n";
	if (val2 == 0) {
		std::cerr << "Division by zero\n";
		return 1;
	}
	std::cout<<"Number division val1 and val2 = "<<val1/val2<<"\n";
	return 0;
}
