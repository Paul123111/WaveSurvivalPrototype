#ifndef WAVESURVIVALPROTOTYPE_SPARSESET_H
#define WAVESURVIVALPROTOTYPE_SPARSESET_H

#include <iosfwd>
#include <vector>
#include <string>

// A sparse set is a data structure that allows insertion, lookup, and deletion in O(1) time
// although it takes up more space

// it works as follows:
// the sparse set is a vector of length m_maxValue+1 and contains indexes to the dense set
// the dense set starts at length 0 and can contain any integer between 0 and m_maxValue

// the dense set is not sorted

// the sparse set contains the index of a number in the dense set at the index of the number
// eg if we take an int x at index y in a dense set of length a and a sparse set of length b
// dense set = [(y elements), x, (a-x elements)]
// sparse set = [(x elements), y, (b-x elements)]

// so for example where m_maxValue = 5 and the placeholder in the sparse set is -1
// dense set = [3, 5, 2]
// sparse set = [-1, -1, 2, 0, -1, 1]

// This implementation uses vectors for the dense set and the sparse set

class SparseSet
{
private:
    std::vector<int> m_denseSet;
    std::vector<int> m_sparseSet;
    int m_numElements = 0;
    int m_maxValue = 0;
public:
    SparseSet(int maxValue);

    bool insertValue(int x);
    int searchValue(int x) const;
    int searchIndex(int x) const; // like searchValue but it just returns the denseSet index
    bool deleteValue(int x);
    bool validValue(int x) const;
    void resize(int maxValue);
    void clear();
    std::vector<int> getDenseSet() const;
    std::vector<int> getSparseSet() const;
    int getNumElements() const;
    int getMaxValue() const;

    // mainly for testing
    bool operator==(const SparseSet& other) const;
    static std::string printVector(std::vector<int> vec);
    void print() const;
};

#endif //WAVESURVIVALPROTOTYPE_SPARSESET_H
