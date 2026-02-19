#include <bits/stdc++.h>

using namespace std;

string ltrim(const string &);
string rtrim(const string &);
vector<string> split(const string &);

// Fungsi pembantu untuk Modular Inverse (Fermat's Little Theorem)
long long power(long long base, long long exp) {
    long long res = 1;
    base %= 1000000007;
    while (exp > 0) {
        if (exp % 2 == 1) res = (res * base) % 1000000007;
        base = (base * base) % 1000000007;
        exp /= 2;
    }
    return res;
}

/*
 * Complete the 'solve' function below.
 */
int solve(int n, int m) {
    const int MOD = 1000000007;
    const int MAX_VAL = 2000005; // Batas n + m = 2.000.000
    
    // Pakai static agar precompute faktorial cuma jalan 1x untuk semua test case
    static vector<long long> fact(MAX_VAL);
    static bool initialized = false;
    
    if (!initialized) {
        fact[0] = 1;
        for (int i = 1; i < MAX_VAL; i++) {
            fact[i] = (fact[i - 1] * i) % MOD;
        }
        initialized = true;
    }
    
    // Logika Advanced: Jalur grid (n+m-2) C (n-1)
    int total_steps = n + m - 2;
    int r = n - 1;
    
    if (r < 0 || r > total_steps) return 0;
    
    long long num = fact[total_steps];
    // den = (r! * (total-r)!) % MOD
    long long den = (fact[r] * fact[total_steps - r]) % MOD;
    
    // Modular Division: num / den sama dengan num * (den^(MOD-2))
    return (num * power(den, MOD - 2)) % MOD;
}

int main()
{
    ofstream fout(getenv("OUTPUT_PATH"));

    string t_temp;
    getline(cin, t_temp);

    int t = stoi(ltrim(rtrim(t_temp)));

    for (int t_itr = 0; t_itr < t; t_itr++) {
        string first_multiple_input_temp;
        getline(cin, first_multiple_input_temp);

        vector<string> first_multiple_input = split(rtrim(first_multiple_input_temp));

        int n = stoi(first_multiple_input[0]);
        int m = stoi(first_multiple_input[1]);

        int result = solve(n, m);

        fout << result << "\n";
    }

    fout.close();

    return 0;
}

// FUNGSI HELPER BAWAAN HACKERRANK (JANGAN DIHAPUS)
string ltrim(const string &str) {
    string s(str);
    s.erase(s.begin(), find_if(s.begin(), s.end(), [](unsigned char ch) { return !isspace(ch); }));
    return s;
}

string rtrim(const string &str) {
    string s(str);
    s.erase(find_if(s.rbegin(), s.rend(), [](unsigned char ch) { return !isspace(ch); }).base(), s.end());
    return s;
}

vector<string> split(const string &str) {
    vector<string> tokens;
    string::size_type start = 0;
    string::size_type end = 0;
    while ((end = str.find(" ", start)) != string::npos) {
        tokens.push_back(str.substr(start, end - start));
        start = end + 1;
    }
    tokens.push_back(str.substr(start));
    return tokens;
}
