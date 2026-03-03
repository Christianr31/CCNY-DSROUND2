// Name: Christian Rodriguez
// ID: 24327838
// The work in this assignment is my own. Any outside sources have been properly cited.
// Class Invariant
// 1.size_type data is a dynamic array. It has memory allocated on the heap with a size of capacity.
// data always is constructed with a capacity value.
// 2. size function returns used. used is the number of items that are stored in the sequence array.
// used has <= capacity and 0 has to be <= used. 0 <= used <= capacity. This condition has to be met because
// we are working from 0 to capacity in the dynamically slotted array and you have to work within exception scenarios
// within individual functions in the implementated functions.
// 3. The current item represents the cursor of where you are at in the array.
// In the isitem() function if (current_index < used) is true, then it returns true.
// if it is false, it's meaning changes to meet specific cases when used inside functions. Check out header file for function details.
// 4.The last item will always be data[used-1]. There will always a range of data[0]-data[used-1]. You can't use data[used] because arrays start in 0 at cpp, which for used it will start at 1. so you have to do used-1.
// Keep the rules in mind for memory safety.
// 5. used increases by 1 in attach() and insert().
// 6.for remove_current used decreases by 1
// 7. For resize changes to private variables depends on the conditions within the function.
#include <iostream>
#include <cstdlib>
#include "sequence2.h"
using namespace std;
#include <cassert>
#include <algorithm>

namespace main_savitch_4
{
    const sequence::size_type sequence::DEFAULT_CAPACITY;
    sequence::sequence(size_type initial_capacity)
    {
        data = new value_type[initial_capacity];
        capacity = initial_capacity;
        used = 0;
        current_index = 0;
    }
    sequence::sequence(const sequence &source)
    {
        data = new value_type[source.capacity];
        capacity = source.capacity;
        used = source.used;
        copy(source.data, source.data + used, data);
        current_index = source.current_index;
    }
    sequence::~sequence()
    {
        delete[] data;
    }

    void sequence::resize(size_type new_capacity)
    {
        value_type *newsizedarray;

        if (new_capacity == capacity)
        {
            return;
        }
        if (new_capacity < used)
        {
            new_capacity = used;
        }
        newsizedarray = new value_type[new_capacity];
        copy(data, data + used, newsizedarray);
        delete[] data;
        data = newsizedarray;
        capacity = new_capacity;
    }
    void sequence::start()
    {
        if (used > 0)
        {
            current_index = 0;
        }
    }
    void sequence::advance()
    {
        assert(is_item());
        ++current_index;
    }

    void sequence::insert(const value_type &entry)
    {
        if (used == capacity)
            resize(used + 1);
        if (!is_item())
            current_index = 0;

        for (int i = used; i > current_index; --i)
        {
            data[i] = data[i - 1];
        }
        data[current_index] = entry;
        ++used;
    }

    void sequence::attach(const value_type &entry)
    {

        if (used == capacity)
            resize(used + 1);

        if (!is_item())
        {
            current_index = used;
        }
        else
        {
            for (size_type i = used; i > current_index + 1; --i)
            {
                data[i] = data[i - 1];
            }
            ++current_index;
        }
        data[current_index] = entry;
        ++used;
    }

    void sequence::remove_current()
    {
        assert(is_item());

        for (int i = current_index; i < used - 1; ++i)
        {
            data[i] = data[i + 1];
        }
        --used;
    }

    void sequence::operator=(const sequence &source)
    {
        value_type *new_data;

        if (this == &source)
            return;
        if (capacity != source.capacity)
        {
            new_data = new value_type[source.capacity];
            delete[] data;
            data = new_data;
            capacity = source.capacity;
        }
        used = source.used;
        copy(source.data, source.data + used, data);
        current_index = source.current_index;
    }
    sequence::size_type sequence::size() const
    {
        return used;
    }

    bool sequence::is_item() const
    {
        return (current_index < used);
    }
    sequence::value_type sequence::current() const
    {
        assert(is_item());
        return data[current_index];
    }
}