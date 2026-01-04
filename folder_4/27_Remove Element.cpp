#include <bits/stdc++.h>
#include <vector>
#include <iostream>
#include <string>
#include <map>
#include <set>
#include <unordered_map>
#include <algorithm>
using namespace std;


class Solution {
public:
    int removeElement(vector<int>& nums, int val) 
    {
        nums.erase(remove(nums.begin() ,nums.end(),val),nums.end());
        return nums.size();
    }
};
