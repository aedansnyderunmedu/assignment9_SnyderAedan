#include <iostream>
using namespace std;

template <typename T> //turns a class into blueprint for placeholder T
class GenericArray
{
	private:
		T *data; //pointer to first element of dynamic array
		int count; //stores number of indices in my array because a standard pointer doesn't store it's size
	public:
		//constructor below
		GenericArray() : data(nullptr), count(0) //used "GenericArray<int> a;". code after : defines members before body
		{
		}
		//copy constructor; both destructors (copy vs original) cannot share or delete the same memory.
		GenericArray(const GenericArray &copy) : data(nullptr), count(copy.count) //begins with same count as original
		{
			if(count > 0)
			{
				data = new T[count];
				for(int i = 0; i < count; i++)
				{
					data[i] = copy.data[i];
				}
			}
		}
		//copy assignment operator
		GenericArray& operator = (const GenericArray &copy)
		{
			if(this != &copy)
			{
				delete[] data;
				count = copy.count;
				data = nullptr;
				if(count > 0)
				{
					data = new T[count]; //new memory for copied array
					for(int i = 0; i < count; i++)
					{
						data[i] = copy.data[i];
					}
				}
			}
			return *this;
		}
		//destructor!!
		~GenericArray()
		{
			delete[] data;
		}
		//element adder
		void addElement(T value)
		{
			T *bigger = new T[count + 1];
			for(int i = 0; i < count; i++)
			{
				bigger[i] = data[i];
			}
			bigger[count] = value;
			delete[] data;
			data = bigger;
			count++;
		}
		//at for returning something at position current index
		T at(int index) const
		{
			if(index < 0 || index >= count)
			{
				cout << "at(): index " << index << " out of bounds! (size is " << count << ")\n"; //error printing
				return T();
			}
			return data[index];
		}
		//size code
		int size() const
		{
			return count;
		}
		//sum code
		T sum() const
		{
			T total = 0;
			for(int i = 0; i < count; i++)
			{
				total += data[i];
			}
			return total;
		}
		//max code
		T max() const
		{
			if(count == 0)
			{
				cout << "max(): empty array.\n";
				return T(); //read 0 instead of nonexistent memory
			}
			T best = data[0];
			for(int i = 1; i < count; i++)
			{
				if(data[i] > best)
				{
					best = data[i];
				}
			}
			return best;
		}
		//minimum code
		T min() const
		{
			if(count == 0)
			{
				cout << "min(): empty array.\n";
				return T();
			}
			T smallest = data[0];
			for(int i = 0; i < count; i++)
			{
				if(data[i] < smallest)
				{
					smallest = data[i];
				}
			}
			return smallest;
		}
		//slice functionality
		T* slice(int begin, int end) const
		{
			if(begin < 0 || end >= count || begin > end)
			{
				cout << "slice(): range " << begin << " to " << end << " invalid (size is " << count << ")\n";
				return nullptr;
			}
			int length = end - begin + 1;
			T *result = new T[length];
			for(int i = 0; i < length; i++)
			{
				result[i] = data[begin + i];
			}
			return result;
		}
};
//main begins
int main()
{
	GenericArray<int> int_array;
	for(int i = 0; i < 12; i++)
	{
		int_array.addElement(i * 2);
	}
	//cout chains
	cout << "size of array: " << int_array.size() << endl;
	cout << "sum of array: " << int_array.sum() << endl;
	cout << "max and min: " << int_array.max() << "\t" << int_array.min() << endl; //tab-separated on one line
	cout << "index 3 stored value: " << int_array.at(3) << endl;
	int_array.at(50); //out of bounds value to demonstrate error behavior
	
	int *sliced_array = int_array.slice(5, 10);
	if(sliced_array != nullptr)
	{
		int sliced_size = 10 - 5 + 1;
		cout << "sliced array: ";
		for(int i = 0; i < sliced_size; i++)
		{
			cout << sliced_array[i] << " ";
		}
		cout << endl;
		delete[] sliced_array;
		sliced_array = nullptr;
	}

	int *bad_slice = int_array.slice(5, 50);
	if(bad_slice != nullptr)
	{
		delete[] bad_slice;
	}

	GenericArray<double> double_array;
	double_array.addElement(1.5);
	double_array.addElement(2.5);
	double_array.addElement(-3.0);
	cout << "double array sum: " << double_array.sum() << endl;
	cout << "double array max and min: " << double_array.max() << "\t" << double_array.min() << endl;

	return 0;
}


