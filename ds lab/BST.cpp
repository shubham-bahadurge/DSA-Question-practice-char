#include <iostream>
#include <string>
using namespace std;

const int SIZE = 101;

struct Client
{
    string name;
    string phone;
    bool occupied = false;
};

class HashTable
{
    Client table[SIZE];
    int method;

    int getKey(string phone)
    {
        int key = 0;

        for (char c : phone)
        {
            key = (key * 10 + (c - '0')) % SIZE;
        }

        return key;
    }

    int hashFunction(string phone)
    {
        return getKey(phone);
    }

    int getIndex(string phone, int i)
    {
        int h1 = hashFunction(phone);

        if (method == 1)
            return (h1 + i) % SIZE;

        else if (method == 2)
            return (h1 + i * i) % SIZE;

        else
        {
            int h2 = 1 + (getKey(phone) % (SIZE - 1));
            return (h1 + i * h2) % SIZE;
        }
    }

public:

    HashTable(int m)
    {
        method = m;
    }

    void insert(string name, string phone)
    {
        for (int i = 0; i < SIZE; i++)
        {
            int index = getIndex(phone, i);

            if (table[index].occupied &&
                table[index].phone == phone)
            {
                cout << "Phone number already exists!\n";
                return;
            }

            if (!table[index].occupied)
            {
                table[index].name = name;
                table[index].phone = phone;
                table[index].occupied = true;

                cout << "Record inserted successfully!\n";
                return;
            }
        }

        cout << "Hash Table is Full!\n";
    }

    void search(string phone)
    {
        for (int i = 0; i < SIZE; i++)
        {
            int index = getIndex(phone, i);

            if (!table[index].occupied)
            {
                cout << "Record not found!\n";
                return;
            }

            if (table[index].phone == phone)
            {
                cout << "\nRecord Found!\n";
                cout << "Name: " << table[index].name << endl;
                cout << "Phone: " << table[index].phone << endl;
                cout << "Index: " << index << endl;
                return;
            }
        }

        cout << "Record not found!\n";
    }

    void display()
    {
        cout << "\n--- Telephone Book Database ---\n";

        for (int i = 0; i < SIZE; i++)
        {
            if (table[i].occupied)
            {
                cout << "Index: " << i
                     << " | Name: " << table[i].name
                     << " | Phone: " << table[i].phone
                     << endl;
            }
        }
    }
};

int main()
{
    int method, choice;
    string name, phone;

    cout << "Select Collision Handling Technique\n";
    cout << "1. Linear Probing\n";
    cout << "2. Quadratic Probing\n";
    cout << "3. Double Hashing\n";

    cout << "Enter your choice: ";
    cin >> method;

    if (method < 1 || method > 3)
    {
        cout << "Invalid choice!\n";
        return 0;
    }

    HashTable ht(method);

    do
    {
        cout << "\n--- TELEPHONE BOOK ---\n";
        cout << "1. Insert Record\n";
        cout << "2. Search Record\n";
        cout << "3. Display Records\n";
        cout << "4. Exit\n";

        cout << "Enter choice: ";
        cin >> choice;

        switch (choice)
        {
            case 1:
                cout << "Enter Name: ";
                cin >> ws;
                getline(cin, name);

                cout << "Enter Phone Number: ";
                cin >> phone;

                ht.insert(name, phone);
                break;

            case 2:
                cout << "Enter Phone Number to Search: ";
                cin >> phone;

                ht.search(phone);
                break;

            case 3:
                ht.display();
                break;

            case 4:
                cout << "Program Exited!\n";
                break;

            default:
                cout << "Invalid Choice!\n";
        }

    } while (choice != 4);

    return 0;
}