#ifndef SHOPPING_H
#define SHOPPING_H

#include <algorithm>
#include <functional>
#include <queue>
#include <utility>
#include <vector>

typedef long long ll; // Row sums and the number of pairs can exceed a 32-bit integer.

struct Answer
{
    ll count,left; // Keep both objectives together so tests cannot ignore the remaining balance.
    Answer(ll count=0,ll left=0):count(count),left(left)
    {
    }
    bool operator==(const Answer& other) const
    {
        return count==other.count&&left==other.left; // Equal counts alone do not establish optimality.
    }
};

// Count and sum all pairs whose discounted price is at most limit.
// Both arrays are sorted increasingly. The first eligible coupon never moves back.
// Stop as soon as the sum exceeds the budget, before large totals can overflow.
inline bool affordable(const std::vector<ll>& price,const std::vector<ll>& coupon,
                       const std::vector<ll>& prefix,ll limit,ll money,
                       ll& count,ll& sum)
{
    int n=static_cast<int>(price.size()),j=0; // j is shared across rows, giving a linear scan.
    count=0; // A successful check must return the complete count for this threshold.
    sum=0; // Partial sums are discarded if the budget test fails.
    for(int i=0;i<n;i++) // Increasing prices make the first eligible coupon move only forward.
    {
        while(j<n&&price[i]-coupon[j]>limit) j++; // Equality is eligible, including duplicate costs.
        ll number=n-j; // Every remaining coupon forms a different usable pair with this item.
        ll cost=price[i]*number-(prefix[n]-prefix[j]); // Sum a whole suffix without enumerating pairs.
        if(cost>money-sum) return false; // Compare before addition to avoid an overflowing total.
        count+=number; // Count multiplicities rather than distinct numeric prices.
        sum+=cost; // After the guard, sum remains between zero and the budget.
    }
    return true; // Only successful checks expose complete count and sum values to the caller.
}

// Binary search the largest integer price limit for which all eligible pairs fit.
// Equal prices are separate purchases: indices, rather than values, identify pairs.
inline Answer thresholdSolve(std::vector<ll> price,std::vector<ll> coupon,ll money)
{
    std::sort(price.begin(),price.end()); // Sorting changes order, not the available pair identities.
    std::sort(coupon.begin(),coupon.end()); // Ascending coupons make eligible values a suffix.
    int n=static_cast<int>(price.size());
    std::vector<ll> prefix(n+1,0); // prefix[k] includes exactly the first k coupon entries.
    for(int i=0;i<n;i++) prefix[i+1]=prefix[i]+coupon[i]; // Retain repeated coupon values.
    ll low=0,high=std::min(money,price.back()-coupon.front()); // Costs above money cannot be bought.
    ll count=0,sum=0; // These outputs are meaningful only when affordable returns true.
    while(low<high) // Invariant: low is feasible and the greatest feasible limit is at most high.
    {
        ll mid=low+(high-low+1)/2; // Round upward so a two-value interval always shrinks.
        if(affordable(price,coupon,prefix,mid,money,count,sum)) low=mid; // Keep feasible limits.
        else high=mid-1; // Positive costs make every larger threshold infeasible as well.
    }
    affordable(price,coupon,prefix,low,money,count,sum); // Recover exact totals after failed checks.
    ll left=money-sum; // All pairs of price at most low have now been paid for.
    // If any pair is still affordable, its price must be low+1. Otherwise the
    // whole next price group would fit, contradicting maximality of low.
    ll extra=std::min(1LL*n*n-count,left/(low+1)); // The pair cap also handles buying everything.
    return Answer(count+extra,left-extra*(low+1)); // Minimum expense maximizes the final balance.
}

struct Entry
{
    ll cost; // The only primary ordering key is the discounted purchase price.
    int row,column; // Indices identify a pair even when many entries have equal values.
    Entry(ll cost,int row,int column):cost(cost),row(row),column(column)
    {
    }
    bool operator>(const Entry& other) const
    {
        if(cost!=other.cost) return cost>other.cost;
        if(row!=other.row) return row>other.row; // Deterministic tie-breaking does not change cost.
        return column>other.column;
    }
};

// Merge N sorted rows without constructing the N*N price matrix.
// Coupon order is decreasing, so each row's discounted prices are increasing.
inline Answer heapSolve(std::vector<ll> price,std::vector<ll> coupon,ll money)
{
    std::sort(coupon.begin(),coupon.end(),std::greater<ll>()); // Best coupon comes first in each row.
    int n=static_cast<int>(price.size());
    std::vector<Entry> first;
    first.reserve(n); // Initial storage remains linear even though there are N*N possible pairs.
    for(int i=0;i<n;i++) first.push_back(Entry(price[i]-coupon[0],i,0)); // Expose each row's minimum.
    std::priority_queue<Entry,std::vector<Entry>,std::greater<Entry> > heap(
        std::greater<Entry>(),std::move(first)); // Build the initial heap from the complete range.
    ll count=0; // Each successful removal represents one purchase of one distinct pair.
    while(!heap.empty()&&heap.top().cost<=money) // If the minimum is too expensive, every pair is.
    {
        Entry now=heap.top(); // Copy indices before removing the heap entry that stores them.
        heap.pop();
        money-=now.cost; // The loop condition ensures that the balance stays nonnegative.
        count++;
        int next=now.column+1; // Only the consumed row needs a new candidate.
        if(next<n) heap.push(Entry(price[now.row]-coupon[next],now.row,next)); // Never reuse a column.
    }
    return Answer(count,money);
}

#endif
