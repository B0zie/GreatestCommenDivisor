#include <iostream>
#include <random>
#include <chrono>
#include <cmath>
#include <vector>
#include "BigInt.hpp"


using namespace std;
using namespace std::chrono;


vector<BigInt> PrimeFactor(long long n){

    vector<BigInt> P;
    // this was simplified there is a discrete math reason
    // its counting and number theory
    for (int p = 2; p <= floor(sqrt(n)); ++p) {
        P.push_back(p);
    }

    BigInt n_BigInt = n;
    vector<BigInt> F;
    for (auto p : P){
        while(n_BigInt%p == 0){
            F.push_back(p);
            n_BigInt = n_BigInt/p;
        }
    }
    if(F.empty()){
        F.push_back(n_BigInt);
    }
    return F;
}

//Composite number
// n = a * b
// 1 < a <= b < n
BigInt MiddleSchoolMethod(long long x = 0, long long y = 26){

    if((x == 0) && (y == 0)){
        return -1; // Error Case
    }
    else if (x == 0){
        return y;
    }
    else if ( y == 0){
        return x;
    }
    else{

        vector <BigInt> xPrimes = PrimeFactor(x);
        vector <BigInt> yPrimes = PrimeFactor(y);
        vector <BigInt> commonPrimes;
        BigInt gcd = 1;

        while ((!xPrimes.empty()) && (!yPrimes.empty())){
            if(xPrimes.front() == yPrimes.front()){
                commonPrimes.push_back(xPrimes.front());
                xPrimes.erase(xPrimes.begin());
                yPrimes.erase(yPrimes.begin());
            }
            else if(xPrimes.front()<yPrimes.front())
                xPrimes.erase(xPrimes.begin());
            else
                yPrimes.erase(yPrimes.begin());
        }

        for(auto nums : commonPrimes){
            gcd *= nums;
        } 

        return gcd;
    }
}

long long Euclid(long long x = 0, long long y = 26){
    
    if (y == 0)
        return x;
    else if ((x%y) == 0){
        return y;
    }
    else{
       return Euclid(y,x%y);
    }
}


void CompareGCD (long long input1, long long input2) {

    cout << "Calculating GCD of " << input1 << ", " <<  input2  << "..." << endl;
    auto start = high_resolution_clock::now();
    cout << "Prime Factor GCD -> " << MiddleSchoolMethod(input1, input2) << endl;
    auto end = high_resolution_clock::now();
    auto duration = duration_cast<milliseconds>(end - start);
    cout << "Prime Factor GCD Time -> " << duration.count() << " milliseconds" << endl;

    start = high_resolution_clock::now();
    cout << "Euclid GCD -> " << Euclid(input1, input2) << endl;
    end = high_resolution_clock::now();
    duration = duration_cast<milliseconds>(end - start);
    cout << "Euclid Time -> " << duration.count() << " milliseconds" << endl;


}

void PrimeFactorExp(long long input1){
    auto start = high_resolution_clock::now();
    vector <BigInt> pFactors = PrimeFactor(input1);
    BigInt sum = 1;
    for (long long  p = 0 ; p < pFactors.size(); ++p ){
        if(p == (pFactors.size()-1)){
            cout << pFactors.at(p);
        }
        else{
            cout << pFactors.at(p) << " * ";
        }
        sum *= pFactors.at(p);
    }
    cout << " = " << sum << endl;
    auto end = high_resolution_clock::now();
    auto duration = duration_cast<milliseconds>(end - start);
    cout << "Prime Factorization Time -> " << duration.count() << " milliseconds" << endl;
}

int main () {
    long long input1, input2;
    int menChoice;
    
    //seed
    random_device rd;
    mt19937_64 gen(rd());
    std::uniform_int_distribution<std::int64_t> dist(1, 1'000'000'000'000LL);  // inclusive: 1 to 1 trillion

    cout << "=====MENU======" << endl;
    cout << "(1) Correctness implementation" << endl;
    cout << "(2) Prime factor Experiment" << endl;
    cout << "(3) GCD Experiment" << endl;
    cout << "(#) other numbers exit" << endl;
    cin >> menChoice;


    if(menChoice == 1){
        if (menChoice == 1){
            int i = 1;
            
            input1 = 1500;
            input2 = 5000;

            while (i <= 2){

                cout << "Experiment " << i <<":" << endl;
                CompareGCD(input1,input2);
                input1 *= 100;
                input1 += 500;
                input2 *= 100;
                input2 += 240;
                ++i;
                cout << endl;
            }
        }
    }
    else if (menChoice == 2){
        cout << "=====Prime Factor Experiments=====" << endl;
        input1 = 1591562550;

        int i = 3;
        while (i <= 4){
            cout << "Experiment " << i <<":" << endl;
            PrimeFactorExp(input1);
            input1 = 99999999999999 * 1000;
            ++i;
            cout << endl;
        }
    }
    else if (menChoice == 3){
        // generate 2 random inputs
        long long max = 99999999999999999;
        long long min = 99999000000000000;
        //long long max = 100;
        //long long min = 10;
        //cout << (max - min) << endl;
        //this math works on smaller numbers
        //it has to be the size
        cout << "Range [" << min << ", "<< max << "]" << endl;
        input1 = (dist(gen) % (max-min+1)) + min;
        input2 = (dist(gen) % (max-min+1)) + min;
        CompareGCD(input1,input2);
    }
    
    return 0;
}