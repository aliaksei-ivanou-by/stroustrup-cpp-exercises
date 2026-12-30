#include <limits>
#include <iostream>
#include <iomanip>

void f(int i, double fpd)
{
	std::cout << "i = " << i << '\t';
	char c = i;
	std::cout << "c = " << c << '\n';

	std::cout << "i = " << i << '\t';
	short s = i;
	std::cout << "s = " << s << '\n';

    // Widen before arithmetic. Both results fit for a 32-bit int.
    std::cout << "i + i = " << 2LL * i << '\n';
    std::cout << "i * i = " << 1LL * i * i << '\n';
    std::cout << "fpd = " << fpd << '\n';
    if (fpd >= std::numeric_limits<float>::lowest() && fpd <= std::numeric_limits<float>::max())
        std::cout << "fps = " << static_cast<float>(fpd) << '\n';
    if (fpd >= std::numeric_limits<int>::min() && fpd <= std::numeric_limits<int>::max())
        std::cout << "i = " << static_cast<int>(fpd) << '\n';
}

void g()
{
	char ch = 0;
	for (int i = 0; i < 500; ++i)
	{
		std::cout << int(ch++) << '\t';
	}
}

int main()
try
{
	std::cout << "g()\n";
	g();

	std::cout << "f() max\n";
	int i = std::numeric_limits<int>::max();
	double d = std::numeric_limits<double>::max();
	f(i, d);

	std::cout << "f() min\n";
	i = std::numeric_limits<int>::min();
	d = std::numeric_limits<double>::min();
	f(i, d);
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