#include <iostream>
#include <vector>

// Subsequence After One Replacement

bool canMakeSubsequence(string s, string t)
{
    int n = s.size(), m = t.size();
    if (n > m)
        return false;
    if (n == 0)
        return true;

    // pref[i] = earliest ending index in t that matches s[0 ... i-1]
    vector<int> pref(n + 1, m);
    pref[0] = -1;
    int j = 0;
    for (int i = 0; i < n; ++i)
    {
        while (j < m && t[j] != s[i])
        {
            j++;
        }
        if (j < m)
        {
            pref[i + 1] = j;
            j++;
        }
        else
        {
            break; // Remaining prefixes cannot be matched
        }
    }

    // suff[i] = latest starting index in t that matches s[i ... n-1]
    vector<int> suff(n + 1, -1);
    suff[n] = m;
    j = m - 1;
    for (int i = n - 1; i >= 0; --i)
    {
        while (j >= 0 && t[j] != s[i])
        {
            j--;
        }
        if (j >= 0)
        {
            suff[i] = j;
            j--;
        }
        else
        {
            break; // Remaining suffixes cannot be matched
        }
    }

    // Check if replacing s[i] leaves at least one character in t between pref[i] and suff[i + 1]
    for (int i = 0; i < n; ++i)
    {
        if (pref[i] + 1 < suff[i + 1])
        {
            return true;
        }
    }

    return false;
}
