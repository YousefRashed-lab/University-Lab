#include "StringOps.h"
using namespace std;

bool equalStrings(const string& s, const string& t)
{
    if (s.length() != t.length())
        return false;

    for (size_t i = 0; i < s.length(); i++) {
        if (s[i] != t[i])
            return false;
    }
    return true;
}

bool isPrefix(const string& s, const string& t)
{
    if (s.length() > t.length())
        return false;

    for (size_t i = 0; i < s.length(); i++) {
        if (s[i] != t[i])
            return false;
    }
    return true;
}

bool isSuffix(const string& s, const string& t)
{
    if (s.length() > t.length())
        return false;

    size_t offset = t.length() - s.length();
    for (size_t i = 0; i < s.length(); i++) {
        if (s[i] != t[offset + i])
            return false;
    }
    return true;
}

int matchLength(const string& text, const string& pattern, int shift)
{
    int n = (int)text.length();
    int m = (int)pattern.length();
    if (shift < 0 || shift >= n || m == 0)
        return 0;

    int j = 0;
    while (j < m && (shift + j) < n && text[shift + j] == pattern[j]) {
        j++;
    }
    return j;
}

MatchResult naiveSearch(const string& text, const string& pattern)
{
    MatchResult result;
    result.comparisons = 0;

    int n = (int)text.length();
    int m = (int)pattern.length();
    if (m == 0 || m > n)
        return result;

    for (int s = 0; s <= n - m; s++) {
        int k = matchLength(text, pattern, s);
        if (k == m) {
            result.shifts.push_back(s);
            result.comparisons += m;
        } else {
            result.comparisons += k + 1;
        }
    }
    return result;
}

int longestPrefixSuffix(const string& s)
{
    int len = (int)s.length();
    for (int k = len - 1; k >= 1; k--) {
        if (isSuffix(s.substr(0, k), s))
            return k;
    }
    return 0;
}

vector<int> computeLPS(const string& pattern)
{
    int m = (int)pattern.length();
    vector<int> lps(m, 0);
    if (m == 0)
        return lps;

    int len = 0;
    int i = 1;
    while (i < m) {
        if (pattern[i] == pattern[len]) {
            len++;
            lps[i] = len;
            i++;
        } else if (len > 0) {
            len = lps[len - 1];
        } else {
            lps[i] = 0;
            i++;
        }
    }
    return lps;
}

MatchResult kmpSearch(const string& text, const string& pattern)
{
    MatchResult result;
    result.comparisons = 0;

    int n = (int)text.length();
    int m = (int)pattern.length();
    if (m == 0 || m > n)
        return result;

    vector<int> lps = computeLPS(pattern);
    int i = 0;
    int j = 0;
    while (i < n) {
        result.comparisons++;
        if (text[i] == pattern[j]) {
            i++;
            j++;
            if (j == m) {
                result.shifts.push_back(i - m);
                j = lps[m - 1];
            }
        } else if (j > 0) {
            j = lps[j - 1];
        } else {
            i++;
        }
    }
    return result;
}

vector<int> lpsByDefinition(const string& pattern)
{
    vector<int> lps;
    for (int q = 0; q < (int)pattern.length(); q++) {
        int value = longestPrefixSuffix(pattern.substr(0, q + 1));
        lps.push_back(value);
    }
    return lps;
}
