#include <iostream>
#include <iomanip>
#include <string>
#include <stdexcept>
using namespace std;

class Baggage;

class Passenger
{
private:
    string name;
    int ticketNo;
    string travelClass;
    double allowance;
    const double absoluteLimit;

public:
    Passenger() : ticketNo(0), allowance(0),
                  absoluteLimit(50) {}

    Passenger& setName(string n)
    {
        name = n;
        return *this;
    }

    Passenger& setClass(string c)
    {
        travelClass = c;

        if (c == "Economy")
            allowance = 20;
        else if (c == "Business")
            allowance = 30;
        else if (c == "First")
            allowance = 40;
        else
            throw invalid_argument("Invalid travel class");

        return *this;
    }

    Passenger& setAllowance(double a)
    {
        if (a <= 0 || a > absoluteLimit)
            throw invalid_argument("Invalid allowance");

        allowance = a;
        return *this;
    }

    void setTicketNo(int t)
    {
        ticketNo = t;
    }

    friend void computeExcessFee(
        Passenger&, Baggage&);
};

class Baggage
{
private:
    int pieces;
    double weight;
    double length, width, height;

public:
    Baggage(int p, double w, double l,
            double wi, double h)
    {
        pieces = p;
        weight = w;
        length = l;
        width = wi;
        height = h;
    }

    friend void computeExcessFee(
        Passenger&, Baggage&);
};

void computeExcessFee(Passenger &p, Baggage &b)
{
    cout << "\n========== BOARDING PASS ==========\n";

    cout << "Passenger Name : " << p.name << endl;
    cout << "Ticket Number  : " << p.ticketNo << endl;
    cout << "Travel Class   : " << p.travelClass << endl;
    cout << "Allowed Weight : " << p.allowance << " kg\n";
    cout << "Actual Weight  : " << b.weight << " kg\n";
    cout << "Baggage Pieces : " << b.pieces << endl;

    if (b.pieces < 1 || b.pieces > 5)
        throw invalid_argument("Baggage pieces must be 1 to 5");

    if (b.weight <= 0 || b.weight > 50)
        throw invalid_argument("Invalid baggage weight");

    if (b.length <= 0 || b.width <= 0 || b.height <= 0 ||
        (b.length + b.width + b.height) > 158)
        throw invalid_argument("Invalid baggage dimensions");

    if (b.weight <= p.allowance)
    {
        cout << "Status : Baggage Accepted\n";
        cout << "Extra Fee : Rs. 0\n";
    }
    else
    {
        double extra = b.weight - p.allowance;
        double fee = extra * 500;

        cout << "Extra Weight : " << extra << " kg\n";
        cout << "Status : Excess Baggage\n";
        cout << "Extra Fee : Rs. " << fee << endl;
    }

    cout << "===================================\n";
}

int main()
{
    string name, travelClass;
    int ticket, pieces;
    double weight, l, w, h;

    try
    {
        for (int i = 1; i <= 5; i++)
        {
            cout << "\nEnter Passenger " << i << " Details\n";

            cout << "Enter Name: ";
            cin >> ws;
            getline(cin, name);

            cout << "Enter Ticket Number: ";
            cin >> ticket;

            cout << "Enter Travel Class (Economy/Business/First): ";
            cin >> travelClass;

            Passenger p;
            p.setName(name)
             .setClass(travelClass);

            p.setTicketNo(ticket);

            cout << "Enter Number of Baggage Pieces: ";
            cin >> pieces;

            cout << "Enter Total Baggage Weight (kg): ";
            cin >> weight;

            cout << "Enter Length Width Height (cm): ";
            cin >> l >> w >> h;

            Baggage b(pieces, weight, l, w, h);

            computeExcessFee(p, b);
        }
    }
    catch (exception &e)
    {
        cout << "\nError: " << e.what() << endl;
    }

    cout << "\nThank You!\n";
    return 0;
}