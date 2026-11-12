#include "sparseSet.h"

#include <iostream>
#include <ostream>

SparseSet::SparseSet(int maxValue) :
    m_numElements(0), m_maxValue(maxValue) {
    m_sparseSet.resize(maxValue+1, -1);
}

void SparseSet::insertValue(int x) {
    if (m_numElements >= m_maxValue) {
        std::cout << "num elements exceeds the maximum value" << std::endl;
        return;
    }
    m_denseSet.push_back(x);
    m_sparseSet.insert(m_sparseSet.begin() + x, m_numElements);
    m_numElements++;
}

int SparseSet::searchValue(int x) {
    if (m_sparseSet[x] == -1) {
        return -1;
    }
    return m_denseSet[m_sparseSet[x]];
}

void SparseSet::deleteValue(int x) {
    int last = m_sparseSet.back();
    m_denseSet[m_sparseSet[x]] = last;
    m_denseSet.pop_back();
    m_numElements--;
    m_sparseSet.insert(m_sparseSet.begin() + x, m_numElements);
    m_sparseSet.insert(m_sparseSet.begin() + last, -1);
}

void SparseSet::resize(int maxValue) {
    m_maxValue = maxValue;
    m_sparseSet.resize(maxValue, -1);
}

void SparseSet::clear() {
    m_denseSet.clear();
    m_sparseSet.clear();
    m_numElements = 0;
}

void SparseSet::print() {
    std::cout << "[";
    for (const int x : m_denseSet) {
        std::cout << x << ", ";
    }
    std::cout << "]" << std::endl;
}
