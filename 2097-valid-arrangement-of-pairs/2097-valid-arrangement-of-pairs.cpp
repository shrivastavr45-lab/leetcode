class Solution {
public:
    unordered_map<int,vector<int>>tab;
    vector<int>path;                 
    void dfs(int now){
        while (!tab[now].empty()){    
            int y=tab[now].back();
            tab[now].pop_back();    
            dfs(y);
        }
        path.push_back(now);       
    }
    vector<vector<int>> validArrangement(vector<vector<int>>& pairs) {
        unordered_map<int,int>dig;   
        for(int i=0;i<pairs.size();i++){
            tab[pairs[i][0]].push_back(pairs[i][1]); 
            dig[pairs[i][0]]++;      
            dig[pairs[i][1]]--;    
        }
        int start=pairs[0][0];       
        for(auto&n:dig)if(n.second==1)start=n.first;
        dfs(start);
        reverse(path.begin(),path.end());
        vector<vector<int>>ans;
        for(int i=0;i+1<path.size();i++)
            ans.push_back({path[i],path[i+1]}); 
        return ans;
    }
};