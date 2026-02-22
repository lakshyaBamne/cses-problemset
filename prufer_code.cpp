/*
    Problem link - https://cses.fi/problemset/task/1134
    
    Thoughts:
    -> The first submission is just brute force algortihm following with some enhancements due to data structures.
    This algorihm runs in N^2(logN) which is too slow.

    ENHANCEMENT REQUIREED to find out smallest element in N which is not present in S.

    -> IDEA: Instead of findin the smallest element in N which is not in S at each iteration,
    we only store the elements which are not in S in the set N and update it on each iteration smartly.
    i.e., if after an iteration the element removed from S is the last duplicate of it, we add it to N.
*/

#include<iostream>
#include<vector>
#include<algorithm>
#include<set>

int main()
{
    int n;
    std::cin >> n;

    std::vector<int> S(n-2);
    std::multiset<int> mst;
    for(int i=0 ; i<n-2 ; i++)
    {
        std::cin >> S[i];
        mst.insert(S[i]);
    }

    std::reverse(S.begin(), S.end());

    std::set<int> N;
    for(int i=1 ; i<=n ; i++)
    {
        if(mst.find(i) == mst.end())
        {
            N.insert(i);
        }
    }

    while(!S.empty())
    {
        std::cout << *N.begin() << " " << S.back() << std::endl;
        N.erase(N.begin());
        auto it = mst.find(S.back());
        mst.erase(it);
        if(mst.find(S.back()) == mst.end())
        {
            N.insert(S.back());
        }
        S.pop_back();
    }

    std::cout << *N.begin() << " ";
    N.erase(N.begin());
    std::cout << *N.begin() << std::endl;

    return 0;
}

