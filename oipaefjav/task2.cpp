#include <iostream>
#include <vector>
#include <cmath>
#include <iterator>

using namespace std;

class PrimeIterator {
private:
    vector<int> primes;
    
    // Решето Эратосфена
    static vector<int> sieve(int limit) {
        vector<int> result;
        if (limit < 2) return result;
        
        vector<bool> is_prime(limit + 1, true);
        is_prime[0] = is_prime[1] = false;
        
        for (int i = 2; i * i <= limit; ++i) {
            if (is_prime[i]) {
                for (int j = i * i; j <= limit; j += i) {
                    is_prime[j] = false;
                }
            }
        }
        
        for (int i = 2; i <= limit; ++i) {
            if (is_prime[i]) {
                result.push_back(i);
            }
        }
        return result;
    }

public:
    // Вложенный класс итератора
    class Iterator {
    private:
        vector<int>::const_iterator it;
        
    public:
        using iterator_category = input_iterator_tag;
        using value_type = int;
        using difference_type = ptrdiff_t;
        using pointer = const int*;
        using reference = const int&;
        
        Iterator(vector<int>::const_iterator pos) : it(pos) {}
        
        reference operator*() const { return *it; }
        pointer operator->() const { return &*it; }
        
        Iterator& operator++() {
            ++it;
            return *this;
        }
        
        Iterator operator++(int) {
            Iterator tmp = *this;
            ++(*this);
            return tmp;
        }
        
        bool operator!=(const Iterator& other) const {
            return it != other.it;
        }
        
        bool operator==(const Iterator& other) const {
            return it == other.it;
        }
    };
    
    explicit PrimeIterator(int limit) : primes(sieve(limit)) {}
    
    Iterator begin() const { return Iterator(primes.begin()); }
    Iterator end() const { return Iterator(primes.end()); }
};
