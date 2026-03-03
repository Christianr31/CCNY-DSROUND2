// Name: Christian Rodriguez
// ID: 24327838
// The work in this assignment is my own. Any outside sources have been properly cited.
#include <iostream>
#include <cstdlib>
#include <cassert>
#include <iomanip>
#include "sequence1.h"
using namespace std;
#include <algorithm>

namespace main_savitch_3
{
    sequence::sequence()
    {
        used = 0;
        current_index = 0;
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
        assert(size() < CAPACITY);

        if (!is_item())
        {
            current_index = 0;
        }

        for (size_type i = used; i > current_index; --i)
        {
            data[i] = data[i - 1];
        }

        data[current_index] = entry;
        ++used;
    }

    void sequence::attach(const value_type &entry)
    {
        assert(size() < CAPACITY);
        if (is_item() == false)
        {
            current_index = used;
        }
        else
        {
            ++current_index;
        }

        for (int i = used; i > current_index; --i)
        {
            data[i] = data[i - 1];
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
