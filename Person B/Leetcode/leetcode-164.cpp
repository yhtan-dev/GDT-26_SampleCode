class Solution {
public:
  int maximumGap(vector<int>& nums) {
    if (nums.size() < 2)
      return 0;
    if (nums.size() == 2) {
      return abs(nums[0]-nums[1]);
    }
    
    int i = 0;

    int max = nums[0];
    for (i = 1; i < nums.size(); i++) {
      max = (max > nums[i]) ? max : nums[i];
    }

    int exp = 1;
    vector<int> counts(10);
    vector<int> temp(nums.size());
    for (exp = 1; max/exp > 0; exp *= 10) {
      countSort(nums, counts, temp, exp);
    }

    int max_gap = 0;
    for (i = 0; i < nums.size()-1; i++) {
      int gap = abs(nums[i] - nums[i + 1]);
      max_gap = (gap > max_gap) ? gap : max_gap;
    }

    return max_gap;

  }

  void countSort(vector<int>& nums, vector<int>& counts, vector<int>& temp, int exp) {
    int i = 0;
    // reset counts
    std::fill(counts.begin(), counts.end(), 0);

    // sum up the counts
    for (i = 0; i < nums.size(); i++) 
      counts[(nums[i] / exp) % 10]++;
    for (i = 1; i < counts.size(); i++)
      counts[i] += counts[i - 1];

    // insert the numbers in sorted order; back to front
    for (i = nums.size() - 1; i >= 0; i--) {
      temp[counts[(nums[i] / exp) % 10] - 1] = nums[i];
      counts[(nums[i] / exp) % 10]--;
    }

    for (i = 0; i < nums.size(); i++) {
      nums[i] = temp[i];
    }

  }
};
