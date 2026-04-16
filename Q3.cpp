// Question 1:

//Yes. A friend function can overload +=, but the left-hand object must be passed by reference so that it can be modified but in practice += is usually implemented as a member function because it naturally modifies the calling object.

#include <iostream>
using namespace std;

class Number{
private:
    int Value;

public:
    Number(int V){
        Value = V;
    }

    friend Number& operator+=(Number &Obj, int X);
};

Number& operator+=(Number &Obj, int X){
    Obj.Value += X;  
    return Obj;
}

int main(){
    Number N1(10);

    N1 += 5;

    cout << "Updated Value Applied" << endl;
}

//Question 2

// Yes, a friend function allows operations between an object and a primitive type, such as Account + int. 

#include <iostream>
using namespace std;

class Account{
private:
    string AccNum;
    string Name;
    double Balance;

public:
    Account(string A,string N,double B){
        AccNum = A;
        Name = N;
        Balance = B;
    }

    friend Account operator+(int Amount, const Account &Obj);
};

Account operator+(int Amount, const Account &Obj){
    return Account(Obj.AccNum, Obj.Name, Obj.Balance + Amount);
}

int main(){

    Account A1("101","John Doe",5000);

    Account A2 = 2000 + A1;

    cout << "Operation Between Primitive and Object Successful" << endl;
}

//Question 3

// No, Even though a friend function has permission to access private members, it still needs an object of the class.

#include <iostream>
using namespace std;

class Test{
private:
    int Value;

public:
    Test(int V){
        Value = V;
    }

    friend void ShowValue(); 
};

void ShowValue(){
    cout << Value << endl;  // Shows an error as no object is passed...
}

int main(){

    ShowValue();

}
