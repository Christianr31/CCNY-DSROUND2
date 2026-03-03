#include <iostream>
#include <cstdlib>
#include <cassert>
#include <iomanip>
#include "stats.h"
using namespace std;

namespace main_savitch_2C
{

    statistician::statistician()
    {
        count = 0;
        total = 0;
        tinyest = 0;
        largest = 0;
    }

    void statistician::next(double r)
    {
        if (count == 0)
        {
            tinyest = r;
            largest = r;
            total += r;
            count++;
        }
        else
        {
            if (r >= largest)
            {
                largest = r;
            }
            if (r <= tinyest)
            {
                tinyest = r;
            }
            count++;
            total += r;
        }
    }

    void statistician::reset()
    {
        count = 0;
        total = 0;
        tinyest = 0;
        largest = 0;
    }

    int statistician::length() const
    {
        return count;
    }

    double statistician::sum() const
    {
        return total;
    }

    double statistician::mean() const
    {
        assert(length() > 0);
        return total / count;
    }

    double statistician::minimum() const
    {
        assert(length() > 0);

        return tinyest;
    }

    double statistician::maximum() const
    {
        assert(length() > 0);
        return largest;
    }

    statistician operator+(const statistician &s1, const statistician &s2)
    {
        main_savitch_2C::statistician allnum;

        allnum.count = s1.count + s2.count;
        allnum.total = s1.total + s2.total;

        // Here I am setting the conditions for when the count is 0
        if (s1.count == 0 && s2.count == 0)
        {
            allnum.tinyest = 0;
            allnum.largest = 0;
        }
        else if (s1.count == 0)
        {
            allnum.tinyest = s2.tinyest;
            allnum.largest = s2.largest;
        }
        else if (s2.count == 0)
        {
            allnum.tinyest = s1.tinyest;
            allnum.largest = s1.largest;
        }
        else // Here I am using if statements to help me determine the largest and tinyest values
        {
            if (s1.tinyest <= s2.tinyest)
                allnum.tinyest = s1.tinyest;
            else
                allnum.tinyest = s2.tinyest;

            if (s1.largest >= s2.largest)
                allnum.largest = s1.largest;
            else
                allnum.largest = s2.largest;
        }

        return allnum;
    }

    statistician operator*(double scale, const statistician &s)
    {
        main_savitch_2C::statistician outcome;

        if (s.length() == 0)
        {
            return outcome;
        }
        outcome.count = s.count;
        outcome.total = s.total * scale;

        outcome.tinyest = s.tinyest * scale;
        outcome.largest = s.largest * scale;

        // this ensures the outcome is actually the largest or smallest
        // it takes in to account if the scale is negative

        if (scale >= 0)
        {
            outcome.tinyest = s.tinyest * scale;
            outcome.largest = s.largest * scale;
        }
        else
        {
            outcome.tinyest = s.largest * scale;
            outcome.largest = s.tinyest * scale;
        }

        return outcome;
    }

    bool operator==(const statistician &s1, const statistician &s2)
    {
        if (s1.length() == 0 && s2.length() == 0)
        {
            return true;
        }

        if (s1.length() > 0 && s2.length() > 0)
        {
            return (s1.length() == s2.length() &&
                    s1.mean() == s2.mean() &&
                    s1.minimum() == s2.minimum() &&
                    s1.maximum() == s2.maximum() &&
                    s1.sum() == s2.sum());
        }

        return false;
    }
}