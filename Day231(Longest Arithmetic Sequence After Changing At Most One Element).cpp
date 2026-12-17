#include <iostream>
#include <vector>

// Longest Arithmetic Sequence After Changing At Most One Element

int longestArithmetic(vector<int> &nums)
{
    int n = nums.size();
    if (n <= 3)
        return n;

    vector<int> left(n, 2), right(n, 2);
    left[0] = 1;
    right[n - 1] = 1;

    for (int i = 2; i < n; ++i)
    {
        if ((long long)nums[i] - nums[i - 1] == (long long)nums[i - 1] - nums[i - 2])
        {
            left[i] = left[i - 1] + 1;
        }
    }

    for (int i = n - 3; i >= 0; --i)
    {
        if ((long long)nums[i + 1] - nums[i] == (long long)nums[i + 2] - nums[i + 1])
        {
            right[i] = right[i + 1] + 1;
        }
    }

    int ans = 3;

    // Case 1: Extend an existing arithmetic subarray by 1 element
    for (int i = 0; i < n; ++i)
    {
        ans = max(ans, left[i]);
        if (i + 1 < n)
            ans = max(ans, left[i] + 1);
        if (i - 1 >= 0)
            ans = max(ans, right[i] + 1);
    }

    // Case 2: Change nums[i] to bridge left and right sides
    for (int i = 1; i < n - 1; ++i)
    {
        long long delta = (long long)nums[i + 1] - nums[i - 1];
        if (delta % 2 == 0)
        {
            long long diff = delta / 2;
            int L = 1, R = 1;

            if (i >= 2 && (long long)nums[i - 1] - nums[i - 2] == diff)
            {
                L = left[i - 1];
            }
            if (i + 2 < n && (long long)nums[i + 2] - nums[i + 1] == diff)
            {
                R = right[i + 1];
            }

            ans = max(ans, L + 1 + R);
        }
    }

    return ans;
}
