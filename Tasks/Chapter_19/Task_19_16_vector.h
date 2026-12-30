#include <memory>
#ifndef TASK_19_16_VECTOR_H
#define TASK_19_16_VECTOR_H

#ifndef TASK_19_16_STDAFX_H
#include "Task_19_16_stdafx.h"
#endif

template<typename T>
class vector
{
private:
	std::unique_ptr<T[]> elem;
	int sz;
	int space;
public:
	vector() :
		elem{ nullptr },
		sz{ 0 },
		space{ 0 }
	{}
	vector(int n) :
		elem{ std::make_unique<T[]>(n) },
		sz{ n },
		space{ n }
	{
		T temp = T();
		for (int i = 0; i < sz; ++i)
		{
			elem[i] = temp;
		}
	}
	int size()
	{
		return sz;
	}
	int capacity()
	{
		return space;
	}
};

template<typename T>
class vectorShort
{
private:
	std::unique_ptr<vector<T>> v;
public:
	vectorShort() :
		v{ std::make_unique<vector<T>>() }
	{
	}
	vectorShort(int n) :
		v{ std::make_unique<vector<T>>(n) }
	{
	}
	int size()
	{
		return v->size();
	}
	int capacity()
	{
		return v->capacity();
	}
};

#endif