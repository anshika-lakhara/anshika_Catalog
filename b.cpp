#include <bits/stdc++.h>
#include "json.hpp"   

using namespace std;
using json = nlohmann::json;

// Convert base-N string to decimal
long long baseToDecimal(const string &value, int base) {
    long long result = 0;
    for (char c : value) {
        int digit;
        if (isdigit(c)) digit = c - '0';
        else digit = 10 + (tolower(c) - 'a');
        result = result * base + digit;
    }
    return result;
}

// Multiply polynomial by (x - root)
vector<long long> multiplyPoly(const vector<long long> &poly, long long root) {
    vector<long long> result(poly.size() + 1, 0);
    for (int i = 0; i < (int)poly.size(); i++) {
        result[i] -= poly[i] * root;
        result[i + 1] += poly[i];
    }
    return result;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    // Read JSON input
    string input, line;
    while (getline(cin, line)) {
        input += line;
    }
    json j = json::parse(input);

    int n = j["keys"]["n"];
    int k = j["keys"]["k"];

    vector<long long> roots;
    for (auto& [key, val] : j.items()) {
        if (key == "keys") continue;
        int base = stoi(val["base"].get<string>());
        string s = val["value"].get<string>();
        roots.push_back(baseToDecimal(s, base));
    }

    // Build polynomial using first k roots
    vector<long long> poly = {1};
    for (int i = 0; i < k; i++) {
        poly = multiplyPoly(poly, roots[i]);
    }

    // Print coefficients
    cout << "Polynomial coefficients: ";
    for (int i = poly.size() - 1; i >= 0; i--) {
        cout << poly[i] << (i == 0 ? "" : " ");
    }
    cout << "\n";

    return 0;
}