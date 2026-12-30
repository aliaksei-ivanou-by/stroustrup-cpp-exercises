#include <string>
#include <iostream>
#include <climits>

bool is_palindrome(const char s[], std::size_t n)
{
	if (n == 0) return true;
	std::size_t first = 0, last = n - 1;
	while (first < last)
	{
		if (s[first] != s[last])
		{
			return false;
		}
		++first;
		--last;
	}
	return true;
}

int main()
try
{
	std::string s;
	while (std::getline(std::cin, s))
	{
		std::cout << s << " is";
		if (!is_palindrome(s.data(), s.size()))
		{
			std::cout << " not";
		}
		std::cout << " a palindrome\n";
	}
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