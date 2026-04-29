class Solution {
public:
    int mySqrt(int x) {
        return (x == 1) ? 1 : Recursive(0, x, x);
    }

    int Recursive(int lower, int upper, int target) {
        long long mid = lower + 0.5f * (upper - lower); 
        long long mid2 = mid*mid;

        if ((target >= mid2 && target < (mid+1)*(mid+1)))
            return mid; // found the answer

        if (target < mid2) 
            return Recursive(lower, mid, target);
        else 
            return Recursive(mid, upper, target);
        
        
    }
};