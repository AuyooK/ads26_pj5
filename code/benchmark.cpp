#include <chrono>
#include <cstdio>
#include <cstdlib>
#include <random>
#include <string>
#include "shopping.h"

struct Case
{
    std::string name; // Preserve the generation family in the CSV output.
    std::vector<ll> price,coupon; // Both algorithms receive these same original, unsorted arrays.
    ll money; // Every recorded case uses the same budget to isolate input structure.
    Case(const std::string& name,int n,ll money):name(name),price(n),coupon(n),money(money)
    {
    }
};

typedef Answer (*Solver)(std::vector<ll>,std::vector<ll>,ll); // Time complete solvers through one interface.

double measure(const Case& input,Solver solve,Answer expected)
{
    std::vector<double> samples; // Retain individual runs instead of adding rounded milliseconds.
    for(int run=0;run<5;run++) // The median limits the influence of one unusually slow run.
    {
        auto start=std::chrono::steady_clock::now(); // Monotonic timing avoids wall-clock adjustments.
        Answer result=solve(input.price,input.coupon,input.money); // Includes copies and sorting for fairness.
        auto finish=std::chrono::steady_clock::now(); // Keep validation and printing outside the timed region.
        if(!(result==expected)) // A fast incorrect result must not enter the performance report.
        {
            std::fprintf(stderr,"Benchmark mismatch: %s\n",input.name.c_str());
            std::exit(1); // Do not emit a partial comparison after a correctness failure.
        }
        samples.push_back(std::chrono::duration<double,std::milli>(finish-start).count());
    }
    std::sort(samples.begin(),samples.end()); // Sort measurements, not the input arrays between trials.
    return samples[2]; // The third of five sorted measurements is the median.
}

int main()
{
    std::vector<Case> cases;
    std::mt19937 rng(20261214); // Same seed and generation order reproduce the numeric inputs.
    int sizes[]={1000,10000,100000}; // Three scales show input-size effects without quadratic storage.
    for(int s=0;s<3;s++)
    {
        int n=sizes[s];
        Case uniform("uniform-"+std::to_string(n),n,1000000);
        for(int i=0;i<n;i++)
        {
            uniform.price[i]=10000+rng()%10000; // Price range stays strictly above all coupon values.
            uniform.coupon[i]=1+rng()%9999; // Mixed costs vary the length of the purchased prefix.
        }
        cases.push_back(uniform);
        Case ties("unit-cost-"+std::to_string(n),n,1000000);
        std::fill(ties.price.begin(),ties.price.end(),2); // Every pair has cost one in this family.
        std::fill(ties.coupon.begin(),ties.coupon.end(),1); // Distinct equal-valued coupons remain usable.
        cases.push_back(ties);
    }
    Case none("unaffordable",100000,1000000); // Isolate preprocessing when no purchase is made.
    std::fill(none.price.begin(),none.price.end(),1000000000);
    std::fill(none.coupon.begin(),none.coupon.end(),1);
    cases.push_back(none);
    Case row("one-cheap-row",100000,1000000); // Only one row contributes affordable entries.
    std::fill(row.price.begin(),row.price.end(),1000000000);
    std::fill(row.coupon.begin(),row.coupon.end(),500000);
    row.price[0]=500001; // This row has 100000 different pairs, each costing one.
    cases.push_back(row);
    Case all("all-affordable",100,1000000); // Check exhaustion of all pairs before the money runs out.
    std::fill(all.price.begin(),all.price.end(),100);
    std::fill(all.coupon.begin(),all.coupon.end(),99);
    cases.push_back(all);
    std::puts("case,n,budget,count,left,threshold_ms,heap_ms");
    for(size_t i=0;i<cases.size();i++)
    {
        const Case& input=cases[i];
        Answer expected=thresholdSolve(input.price,input.coupon,input.money); // Validate every measured call.
        double threshold=measure(input,thresholdSolve,expected); // Run the same complete solving workload.
        double heap=measure(input,heapSolve,expected); // Each run checks both count and remaining balance.
        std::printf("%s,%zu,%lld,%lld,%lld,%.6f,%.6f\n",input.name.c_str(),
                    input.price.size(),input.money,expected.count,expected.left,threshold,heap);
    }
    return 0;
}
