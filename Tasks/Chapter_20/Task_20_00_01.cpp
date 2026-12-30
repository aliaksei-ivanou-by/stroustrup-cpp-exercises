#include <iostream>
#include <vector>
double* high(double* first, double* last)
{
	if (first == last) return last;
	double h = *first;
	double* high = first;
	for (double* p = first; p != last; ++p)
	{
		if (h < *p)
		{
			high = p;
			h = *p;
		}
	}
	return high;
}
// Example calls from the text, with the input ranges supplied by the caller.
void compare_ranges(double* jack_data, int jack_count, std::vector<double>& jill_data)
{
    if (!jack_data || jack_count <= 0 || jill_data.empty()) return;
    double* jack_high = high(jack_data, jack_data + jack_count);
    double* jill_high = high(jill_data.data(), jill_data.data() + jill_data.size());
    std::cout << *jack_high << ' ' << *jill_high << '\n';
}
