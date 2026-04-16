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

        double GetBalance(){
            return Balance;
        }

        Account operator+(const Account &obj){
            return Account(AccNum,Name,Balance + obj.Balance);
        }

        Account &operator -=(double Amount){
            Balance -= Amount;
            return *this;
        }

        Account &operator +=(double Amount){
            Balance += Amount;
            return *this;
        }

        bool operator>(const Account &obj){
            return Balance > obj.Balance;
        }

        friend ostream & operator << (ostream &out , const Account &obj);
};

ostream& operator << (ostream & out , const Account &obj){
    out << "Account Number: " << obj.AccNum << " | Holder: " << obj.Name << " | Balance: " << obj.Balance;
    return out;
}

int main(){

    Account A1("101","John Doe",5000);
    Account A2("102","Alice Smith",3000);

    Account A3 = A1 + A2;

    cout << "Total Balanc : " << A3.GetBalance() << endl;

    A1 -= 2000;
    A2 += 2000;

    cout << "\nAfter Transfer:" << endl;
    cout << "John Doe's New Balance: " << A1.GetBalance() << endl;
    cout << "Alice Smith's New Balance: " << A2.GetBalance() << endl;

    cout << "Comparison:" << endl;

    if(A1 > A2){
        cout << "John Doe has more balance than Alice Smith." << endl;
    }
    else{
        cout << "John Doe has less balance than Alice Smith." << endl;
    }

    cout << "Final Account Details:" << endl;
    cout << A1 << endl;
    cout << A2 << endl;

}
