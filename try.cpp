#include <iostream>
#include <algorithm>

class dynamic {
protected:
    int* data;
    int size;

public:
    dynamic(int n) {
        if (n <= 0) {
            std::cout << "Size must be more than '0'" << std::endl;
            size = 0;
            data = nullptr;
        } else {
            size = n;
            data = new int[size];
            for (int i = 0; i < size; i++) {
                data[i] = 0;
            }

        }
    }

    dynamic(const dynamic& other) {
        size = other.size;
        data = new int[size];
        for (int i = 0; i < size; i++) {
            data[i] = other.data[i];
        }
    }

    ~dynamic() {
        delete[] data;
    }

    void set_value(int index, int value) {
        if (index < 0 || index >= size) {
            std::cout << "Index is out of range" << std::endl;
            return;
        }
        if (value < -100 || value > 100) {
            std::cout << "Value must be from -100 to 100" << std::endl;
            return;
        }
        data[index] = value;
    }

    int get_value(int index) const {
        if (index < 0 || index >= size) {
            std::cout << "Index is out of range" << std::endl;
            return 0;
        }
        return data[index];
    }

    int get_size() const {
        return size;
    }

    void print() const {
        std::cout << size << " lines of elements of the array:" << std::endl;
        for (int i = 0; i < size; i++) {
            std::cout << i << " - " << data[i] << std::endl;
        }
    }

    void add_value(int value) {
        if (value < -100 || value > 100) {
            std::cout << "Value must be from -100 to 100" << std::endl;
            return;
        }

        int* newest = new int[size + 1];
        for (int i = 0; i < size; i++) {
            newest[i] = data[i];
        }
        newest[size] = value;
        size++;
        delete[] data;
        data = newest;
    }

    dynamic add_array(const dynamic& other) const {
        dynamic result(*this);
        for (int i = 0; i < result.size; i++) {
            if (i < other.size) {
                result.data[i] += other.data[i];
            }
            if (result.data[i] < -100 || result.data[i] > 100) {
                std::cout << "Result out of range!" << std::endl;
                return result;
            }
        }
        return result;
    }

    dynamic subtract_array(const dynamic& other) const {
        dynamic result(*this);
        for (int i = 0; i < result.size; i++) {
            if (i < other.size) {
                result.data[i] -= other.data[i];
            }
            if (result.data[i] < -100 || result.data[i] > 100) {
                std::cout << "Result is out of range" << std::endl;
                return result;
            }
        }
        return result;
    }
};

class updated : public dynamic {
public:
    updated(int n) : dynamic(n) {}
    updated(const dynamic& other) : dynamic(other) {}

    double average() const {
        if (size == 0) {
            std::cout << "Cannot calculate average of empty array" << std::endl;
            return 0.0;
        }
        double sum = 0;
        for (int i = 0; i < size; i++) sum += data[i];
        return sum / size;
    }

    double median() const {
        if (size == 0) {
            std::cout << "Cannot calculate median of empty array" << std::endl;
            return 0.0;
        }
        
        int* temp = new int[size];
        for (int i = 0; i < size; i++) {
            temp[i] = data[i];
        }
        
        std::sort(temp, temp + size);

        double med;
        if (size % 2 == 0)
            med = (temp[size / 2 - 1] + temp[size / 2]) / 2.0;
        else
            med = temp[size / 2];

        delete[] temp;
        return med;
    }

    int min() const {
        if (size == 0) {
            std::cout << "Cannot get minimum of empty array" << std::endl;
            return 0;
        }
        int min_val = data[0];
        for (int i = 1; i < size; i++)
            if (data[i] < min_val) min_val = data[i];
        return min_val;
    }

    int max() const {
        if (size == 0) {
            std::cout << "Cannot get maximum of empty array" << std::endl;
            return 0;
        }
        int max_val = data[0];
        for (int i = 1; i < size; i++)
            if (data[i] > max_val) max_val = data[i];
        return max_val;
    }
};

int main() {
    std::cout << "Testing. . ." << std::endl;

    updated arr(5);
    arr.set_value(0, 98);
    arr.set_value(1, 65);
    arr.set_value(2, 23);
    arr.set_value(3, 4);
    arr.set_value(4, 17);

    std::cout << "Your array:" << std::endl;
    arr.print();

    std::cout << "Average of the array: " << arr.average() << std::endl;
    std::cout << "Median of the array: " << arr.median() << std::endl;
    std::cout << "Minimum of the array: " << arr.min() << std::endl;
    std::cout << "Maximum of the array: " << arr.max() << std::endl;
    return 0;
}
