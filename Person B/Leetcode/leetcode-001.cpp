class Solution {
public:
    vector<int> twoSum(vector<int>& nums, int target) {
        vector<int> out(2);
        out[0] = -1;
        out[1] = -2;

        // set up the hashmap
        unordered_map<int, int> map;
        for (int i = 0; i < nums.size(); i++) {
            map.emplace(nums[i], i);
        }

        // find the pair
        int delta = 0;
        for (int i = 0; i < nums.size(); i++) {
            delta = target - nums[i];
            if (map.find(delta) == map.end()) 
                continue; // didn't find
            if (map[delta] == i)
                continue; // same value
            // else, found
            out[0] = i;
            out[1] = map[delta];
            break;
        }


        return out;
    }
};