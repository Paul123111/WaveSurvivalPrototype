#include "sparseSet.h"

#include <iostream>
#include <iterator>
#include <ostream>
#include <sstream>

SparseSet::SparseSet(const int maxValue) :
    m_numElements(0), m_maxValue(maxValue) {
    m_sparseSet.resize(maxValue+1, -1);
}

bool SparseSet::insertValue(const int x) {
    // check x is valid and that x is not already in set
    if (!validValue(x) || m_sparseSet[x] != -1) return false;
    m_denseSet.push_back(x);
    m_sparseSet[x] = m_numElements;
    m_numElements++;
    return true;
}

int SparseSet::searchValue(const int x) const {
    if (!validValue(x)) {
        return -1;
    }
    int index = m_sparseSet[x];
    if (index == -1) {
        return -1;
    }
    return m_denseSet[index];
}

int SparseSet::searchIndex(const int x) const {
    if (!validValue(x)) {
        return -1;
    }
    return m_sparseSet[x];
}

bool SparseSet::deleteValue(const int x) {
    // replace x with the last element of the set, then delete the last element of set
    if (searchValue(x) == -1) return false;
    const int xDenseIndex = m_sparseSet[x];
    const int lastDenseElement = m_denseSet.back();
    m_sparseSet[x] = -1;
    m_sparseSet[lastDenseElement] = xDenseIndex;
    m_denseSet[xDenseIndex] = lastDenseElement;
    m_denseSet.pop_back();
    m_numElements--;
    return true;
}

bool SparseSet::validValue(const int x) const {
    return x >= 0 && x <= m_maxValue;
}

void SparseSet::resize(const int maxValue) {
    // will properly delete every value if sparse set is made smaller
    // not super optimised but this probably wont be used much
    if (maxValue < m_maxValue) {
        for (int i = maxValue+1; i < m_maxValue+1; i++) {
            deleteValue(i);
        }
    }
    m_maxValue = maxValue;
    m_sparseSet.resize(maxValue+1, -1);
}

void SparseSet::clear() {
    // not 100% optimal, will make better if it becomes a problem
    m_denseSet.clear();
    m_sparseSet.clear();
    m_sparseSet.resize(m_maxValue+1, -1);
    m_numElements = 0;
}

std::string SparseSet::printVector(std::vector<int> vec) {
    std::ostringstream oss;
    oss << "[";
    std::copy(vec.begin(), vec.end(), std::ostream_iterator<int>(oss, ", "));
    std::string result = oss.str();
    if (result.size() > 2) result.erase(result.size()-2); // trim trailing comma
    result += ']';
    return result;
}
void SparseSet::print() const {
    std::string result = "";
    result += printVector(m_sparseSet) + '\n';
    result += printVector(m_denseSet);
    std::cout << result << std::endl;
}

bool SparseSet::operator==(const SparseSet& other) const {
    return m_denseSet == other.m_denseSet &&
        m_sparseSet == other.m_sparseSet &&
            m_numElements == other.m_numElements &&
                m_maxValue == other.m_maxValue;
}

std::vector<int> SparseSet::getDenseSet() const {
    return m_denseSet;
}

std::vector<int> SparseSet::getSparseSet() const {
    return m_sparseSet;
}

int SparseSet::getNumElements() const {
    return m_numElements;
}

int SparseSet::getMaxValue() const {
    return m_maxValue;
}
