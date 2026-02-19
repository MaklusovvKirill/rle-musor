#include <string>
#include <cctype>

using namespace std;

string compress_rle(const string& input) {
    if (input.empty()) return "";
    
    string result;
    char current = input[0];
    int count = 1;
    
    for (size_t i = 1; i < input.length(); ++i) {
        if (input[i] == current) {
            ++count;
        } else {
            result += current;
            result += to_string(count);
            current = input[i];
            count = 1;
        }
    }
    // Don't forget the last group
    result += current;
    result += to_string(count);
    
    return result;
}

string decompress_rle(const string& input) {
    string result;
    
    for (size_t i = 0; i < input.length(); ) {
        char symbol = input[i++];
        
        // Parse the number (can be multi-digit)
        int count = 0;
        while (i < input.length() && isdigit(input[i])) {
            count = count * 10 + (input[i] - '0');
            ++i;
        }
        
        // Expand
        result.append(count, symbol);
    }
    
    return result;
}
