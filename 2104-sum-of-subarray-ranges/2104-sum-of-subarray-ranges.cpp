class Solution {
public:
    long long subArrayRanges(vector<int>& nums) {
        int n = nums.size();

        long long maxSum = 0, minSum = 0;
        vector<int> st;

        // Sum of subarray maximums
        for (int i = 0; i <= n; i++) {
            while (!st.empty() &&
                   (i == n || nums[st.back()] <= nums[i])) {

                int mid = st.back();
                st.pop_back();

                int left = st.empty() ? mid + 1 : mid - st.back();
                int right = i - mid;

                maxSum += 1LL * nums[mid] * left * right;
            }

            st.push_back(i);
        }

        st.clear();

        // Sum of subarray minimums
        for (int i = 0; i <= n; i++) {
            while (!st.empty() &&
                   (i == n || nums[st.back()] >= nums[i])) {

                int mid = st.back();
                st.pop_back();

                int left = st.empty() ? mid + 1 : mid - st.back();
                int right = i - mid;

                minSum += 1LL * nums[mid] * left * right;
            }

            st.push_back(i);
        }

        return maxSum - minSum;
    }
};