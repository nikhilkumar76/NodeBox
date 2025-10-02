#include <bits/stdc++.h>
using namespace std;

class NumArray {
    vector<int> tree;
    int n;
public:
    NumArray(vector<int>& nums) {
        n = nums.size();
        tree.resize(2*n);
        for (int i = 0; i < n; ++i) tree[i+n] = nums[i];
        for (int i = n-1; i > 0; --i) tree[i] = tree[2*i] + tree[2*i+1];
    }

    void update(int index, int val) {
        index += n;
        tree[index] = val;
        while (index > 1) {
            index /= 2;
            tree[index] = tree[2*index] + tree[2*index+1];
        }
    }

    int sumRange(int left, int right) {
        left += n; right += n;
        int sum = 0;
        while (left <= right) {
            if (left % 2 == 1) sum += tree[left++];
            if (right % 2 == 0) sum += tree[right--];
            left /= 2; right /= 2;
        }
        return sum;
    }
};

int main() {
    vector<int> nums = {1,3,5};
    NumArray obj(nums);
    cout << obj.sumRange(0,2) << endl;
    obj.update(1,2);
    cout << obj.sumRange(0,2) << endl;
    return 0;
}
