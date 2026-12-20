#include <iostream>
#include <vector>

// Check If String Is a Prefix of Array

bool isPrefixString(string s, vector<string> &words)
{
    string check;

    for (string &word : words)
    {
        check += word;

        if (check == s)
            return true;
    }

    return false;
}
