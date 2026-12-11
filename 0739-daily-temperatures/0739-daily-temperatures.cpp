class Solution {
public:
    vector<int> dailyTemperatures(vector<int>& temperatures) {
        int n = temperatures.size();
        stack<int>stack;
        vector<int>ans(n,0);
        
        for(int i=0;i<n;i++){
            while(!stack.empty() && temperatures[i]>temperatures[stack.top()]){
                int prevIdx = stack.top();
                stack.pop();
                ans[prevIdx]=i-prevIdx;
            }
            stack.push(i);
            

        }
        return ans;
        
    }
};