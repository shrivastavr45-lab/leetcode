class Solution {
public:
    long long lcm(int a, int b){
        return (a*1LL*b)/__gcd(a,b);
    }
    long long nummul(long long mid,int n,int a,int b,int c){
        long long cnt=0;
        cnt+= (mid/a) + (mid/b) + (mid/c);
        vector<long long> st;
        st.push_back(lcm(a,b)); st.push_back(lcm(b,c)); st.push_back(lcm(a,c));
        for(auto ele:st){
            cnt-=(mid/ele);
        }
        long long g = lcm(a,b);
        g=lcm(g,c);
        cnt+=(mid/g);
        return cnt;
    }
    int nthUglyNumber(int n, int a, int b, int c) {
        //BS on the total number of multiples jo aagae till mid
        // if num > n --> hi=mid-1
        // else lo=mid+1
        long long lo=min({a,b,c});
        long long hi = n*1LL*max({a,b,c});
        long long ans;
        while(lo<=hi){
            long long mid = (lo+hi)/2;
            if(nummul(mid,n,a,b,c)==n){
                ans=mid;
                hi=mid-1;
            }
            else if(nummul(mid,n,a,b,c)>n){
                hi=mid-1;
            }
            else{
                lo=mid+1;
            }
        }
        return ans;
    }
};