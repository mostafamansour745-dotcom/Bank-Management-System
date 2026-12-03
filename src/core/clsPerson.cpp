#include "core/clsPerson.h"

clsPerson::clsPerson(string FirstName, string LastName, string Email, string Phone)
{
    _FirstName = FirstName;
    _LastName = LastName;
    _Email = Email;
    _Phone = Phone;
}

void clsPerson::SetFirstName(string FirstName)
{
    _FirstName = FirstName;
}

string clsPerson::GetFirstName()
{
    return _FirstName;
}

void clsPerson::SetLastName(string LastName)
{
    _LastName = LastName;
}

string clsPerson::GetLastName()
{
    return _LastName;
}

void clsPerson::SetEmail(string Email)
{
    _Email = Email;
}

string clsPerson::GetEmail()
{
    return _Email;
}

void clsPerson::SetPhone(string Phone)
{
    _Phone = Phone;
}

string clsPerson::GetPhone()
{
    return _Phone;
}

string clsPerson::FullName()
{
    return _FirstName + " " + _LastName;
}

void clsPerson::Print()
{
    cout << "\nInfo:";
    cout << "\n___________________";
    cout << "\nFirstName: " << _FirstName;
    cout << "\nLastName : " << _LastName;
    cout << "\nFull Name: " << FullName();
    cout << "\nEmail    : " << _Email;
    cout << "\nPhone    : " << _Phone;
    cout << "\n___________________\n";
}
