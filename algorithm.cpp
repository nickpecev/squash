#include <iostream>
#include <vector>

using namespace std;

vector<int> compress(const vector<int>& data) {
    if (data.empty()) return {};

    vector<int> encoded;

    encoded.push_back(data[0]);

    for (int i = 1; i < data.size(); i++) {
        encoded.push_back(data[i] - data[i - 1]);
    }

    return encoded;
}

vector<int> decompress(const vector<int>& encoded) {
    if (encoded.empty()) return {};

    vector<int> decoded;

    decoded.push_back(encoded[0]);

    for (int i = 0; i < encoded.size(); i++) {
        decoded.push_back(decoded.back() + encoded[i]);
    }

    return decoded;
}