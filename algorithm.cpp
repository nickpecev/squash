#include <iostream>
#include <vector>

using namespace std;

vector<int> compress(const vector<int>& data) {
    if (data.empty()) return {};

    vector<int> encoded;

    encoded.push_back(data[0]);

    for (size_t i = 1; i < data.size(); i++) {
        encoded.push_back(data[i] - data[i - 1]);
    }

    return encoded;
}

vector<int> decompress(const vector<int>& encoded) {
    if (encoded.empty()) return {};

    vector<int> decoded;

    decoded.push_back(encoded[0]);

    for (size_t i = 1; i < encoded.size(); i++) {
        decoded.push_back(decoded.back() + encoded[i]);
    }

    return decoded;
}

int main() {
    vector<int> prices = {
        50, 52, 51, 53, 53
    };

    vector<int> compressed = compress(prices);
    vector<int> decompressed = decompress(compressed);

    for (int value : compressed) {
        cout << value << " ";
    }

    cout << "\n";

    cout << (prices == decompressed ? "PASS" : "FAIL");
}