#include <utility>
#include <initializer_list>
#include <vector>
#include <algorithm>
#include <iostream>
#include <cassert>
#include <stdexcept>
#include <typeinfo>

template <typename T>
class ExtArray
{
private:
	std::vector<T> extended_array;
	size_t _size;
public:
	ExtArray(std::initializer_list<T> l) : extended_array(l)
	{
		_size = l.size();
	}

	ExtArray(int size) : _size(size)
	{
		extended_array.resize(_size);
	}

	T& operator[](size_t index)
	{
		return extended_array[index];
	}

	size_t size()
	{
		return _size;
	}

	double mean()
	{
		if (_size == 0) return 0.0;

		double sum = 0;
		for (size_t i = 0; i < _size; i++)
		{
			sum += extended_array[i];
		}
		return sum / _size;
	}

	double mean(size_t start, size_t end)
	{
		if (start >= end || end > _size)
		{
			throw std::invalid_argument("Invalid range numbers");
		}

		double sum = 0;
		for (size_t i = start; i < end; i++)
		{
			sum += extended_array[i];
		}
		return sum / (end - start);
	}

	double median()
	{
		if (_size == 0) return 0.0;

		std::vector<T> temp_array;
		std::copy(extended_array.begin(), extended_array.end(), back_inserter(temp_array));
		std::sort(temp_array.begin(), temp_array.end());
		if (_size % 2 == 1)
		{
			return temp_array[_size / 2];
		}
		else
		{
			return static_cast<double>(temp_array[(_size / 2) - 1] + temp_array[_size / 2]) / 2;
		}
	}

	std::pair<T, int> mode()
	{
		if (_size == 0)
		{
			return std::pair<T, int>(0, 0);
		}

		T max = extended_array[0], cmax = 0, rmax = 0;
		for (int i = 0; i < _size; i++)
		{
			if (cmax > rmax)
			{
				rmax = cmax;
				max = extended_array[i - 1];
			}
			cmax = 0;
			for (int j = i; j < _size; j++)
			{
				if (extended_array[j] == extended_array[i])
				{
					cmax++;
				}
			}
		}

		if (cmax > rmax)
		{
			rmax = cmax;
			max = extended_array[_size - 1];
		}

		return std::pair<T, int>(max, rmax);
	}

	int checkSum()
	{
		if (typeid(T) != typeid(int) && typeid(T) != typeid(bool))
		{
			throw std::bad_typeid();
		}

		int count_ones = 0;
		for (size_t i = 0; i < _size; i++)
		{
			if (typeid(T) == typeid(int))
			{
				if (extended_array[i] != 0 && extended_array[i] != 1)
				{
					throw std::logic_error("Array contains values other than 0 and 1");
				}
			}

			if (extended_array[i] == 1)
			{
				count_ones++;
			}
		}
		return count_ones;
	}
};

void test_assignment_1()
{
	ExtArray<int> empty_arr(0);

	assert(empty_arr.size() == 0);
	assert(empty_arr.mean() == 0.0);
	assert(empty_arr.median() == 0.0);

	std::pair<int, int> empty_mode = empty_arr.mode();
	assert(empty_mode.first == 0);
	assert(empty_mode.second == 0);

	std::cout << "[Test 1] Empty array check passed successfully." << std::endl;
}

void test_assignment_2()
{
	ExtArray<double> arr = { 1.0, 2.0, 3.0, 4.0, 5.0 };

	assert(arr.mean(1, 4) == 3.0);

	bool exception_thrown = false;
	try {
		arr.mean(4, 2);
	}
	catch (const std::invalid_argument& e) {
		exception_thrown = true;
	}
	assert(exception_thrown == true);

	exception_thrown = false;
	try {
		arr.mean(2, 2);
	}
	catch (const std::invalid_argument& e) {
		exception_thrown = true;
	}
	assert(exception_thrown == true);

	std::cout << "[Test 2] Range mean check passed successfully." << std::endl;
}

void test_assignment_3()
{
	ExtArray<double> double_arr = { 1.0, 0.0 };
	bool bad_type_thrown = false;
	try {
		double_arr.checkSum();
	}
	catch (const std::bad_typeid& e) {
		bad_type_thrown = true;
	}
	assert(bad_type_thrown == true);

	ExtArray<int> invalid_int_arr = { 1, 0, 2, 1 };
	bool logic_error_thrown = false;
	try {
		invalid_int_arr.checkSum();
	}
	catch (const std::logic_error& e) {
		logic_error_thrown = true;
	}
	assert(logic_error_thrown == true);

	ExtArray<int> valid_int_arr = { 1, 0, 1, 1, 0 };
	assert(valid_int_arr.checkSum() == 3);

	ExtArray<bool> valid_bool_arr = { true, false, true };
	assert(valid_bool_arr.checkSum() == 2);

	std::cout << "[Test 3] CheckSum validation passed successfully." << std::endl;
}

int main()
{
	test_assignment_1();
	test_assignment_2();
	test_assignment_3();

	std::cout << "\nALL UNIT TESTS PASSED SUCCESSFULLY!" << std::endl;
	return 0;
}
