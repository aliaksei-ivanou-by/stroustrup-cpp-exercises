#include "iostream"
int main()
{
	std::cout<<"Please, enter distance in miles: \n";
	double miles=0;
	if (!(std::cin >> miles)) return 1;
	double km=miles*1.609344;
	std::cout<<"In "<<miles<<" miles there are "<<km<<" km.\n";
	return 0;
}
