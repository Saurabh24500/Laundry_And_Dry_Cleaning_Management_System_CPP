#include <iostream>
#include <fstream>
#include <string>
#include <limits>
using namespace std;

class Item
{
public:
    int itemId;
    string itemName;

public:
    Item()
    {
        itemId = 0;
        itemName = "";
    }
    Item(int id, const string &n)
    {
        itemId = id;
        itemName = n;
    }
    Item(const Item &i)
    {
        itemId = i.itemId;
        itemName = i.itemName;
    }
    Item &operator=(const Item &i)
    {
        if (this != &i)
        {
            itemId = i.itemId;
            itemName = i.itemName;
        }
        return *this;
    }
    void setId(int id)
    {
        itemId = id;
    }
    void setItemId(int id)
    {
        itemId = id;
    }
    virtual int getId() const
    {
        return itemId;
    }
    const string &getItemName() const
    {
        return itemName;
    }
    virtual void display() const
    {
        cout << "Item ID: " << itemId << " | Name: " << itemName << endl;
    }
};

class Service
{
public:
    int serviceId;
    string serName;

public:
    Service()
    {
        serviceId = 0;
        serName = "";
    }
    Service(int id, const string &n)
    {
        serviceId = id;
        serName = n;
    }
    Service(const Service &s)
    {
        serviceId = s.serviceId;
        serName = s.serName;
    }
    Service &operator=(const Service &s)
    {
        if (this != &s)
        {
            serviceId = s.serviceId;
            serName = s.serName;
        }
        return *this;
    }
    void setId(int id)
    {
        serviceId = id;
    }
    void setServiceId(int id)
    {
        serviceId = id;
    }
    virtual int getId() const
    {
        return serviceId;
    }
    const string &getSerName() const
    {
        return serName;
    }
    virtual void display() const
    {
        cout << "Service ID: " << serviceId << " | Name: " << serName << endl;
    }
};

class ItemPriceMaster : public Item, public Service
{
public:
    int itemPriceId;
    double price;

public:
    ItemPriceMaster()
    {
        itemPriceId = 0;
        price = 0;
    }
    void setId(int id)
    {
        itemPriceId = id;
    }
    int getId() const
    {
        return itemPriceId;
    }
    double getPrice() const
    {
        return price;
    }
    void setPrice(double p)
    {
        if (p < 0)
            throw "Price cannot be negative";

        price = p;
    }
    void setItemService(const Item &i, const Service &s)
    {
        Item::operator=(i);
        Service::operator=(s);
    }
    bool matches(int iId, int sId) const
    {
        return itemId == iId && serviceId == sId;
    }
    void display() const
    {
        cout << "\nPrice ID: " << itemPriceId << endl;
        cout << "Price: " << price << endl;

        Item::display();
        Service::display();
    }
};

void insertItem()
{
    Item obj;

    cout << "\nEnter Item ID: ";
    cin >> obj.itemId;

    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    cout << "Enter Item Name: ";
    getline(cin, obj.itemName);

    ofstream fout("Item.txt", ios::app);

    if (!fout)
    {
        cout << "\nFile opening error!";
        return;
    }

    fout << obj.itemId << endl;
    fout << obj.itemName << endl;

    fout.close();

    cout << "\nItem inserted successfully!";
}

void viewItem()
{
    Item obj;

    ifstream fin("Item.txt");

    if (!fin)
    {
        cout << "\nNo Item records found!";
        return;
    }

    cout << "\n========== ITEM RECORDS ==========\n";

    bool found = false;

    while (fin >> obj.itemId)
    {
        fin.ignore(numeric_limits<streamsize>::max(), '\n');

        if (!getline(fin, obj.itemName))
            break;

        obj.display();

        found = true;
    }

    if (!found)
        cout << "\nNo records available!";

    fin.close();
}
void insertService()
{
    Service obj;

    cout << "\nEnter Service ID: ";
    cin >> obj.serviceId;

    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    cout << "Enter Service Name: ";
    getline(cin, obj.serName);

    ofstream fout("Service.txt", ios::app);

    if (!fout)
    {
        cout << "\nFile opening error!";
        return;
    }

    fout << obj.serviceId << endl;
    fout << obj.serName << endl;

    fout.close();

    cout << "\nService inserted successfully!";
}

void viewService()
{
    Service obj;

    ifstream fin("Service.txt");

    if (!fin)
    {
        cout << "\nNo Service records found!";
        return;
    }

    cout << "\n========== SERVICE RECORDS ==========\n";

    bool found = false;

    while (fin >> obj.serviceId)
    {
        fin.ignore(numeric_limits<streamsize>::max(), '\n');

        if (!getline(fin, obj.serName))
            break;

        obj.display();

        found = true;
    }

    if (!found)
        cout << "\nNo records available!";

    fin.close();
}

void insertPrice()
{
    ItemPriceMaster obj;

    int itemId, serviceId;
    string itemName, serviceName;
    double price;

    cout << "\nEnter Price ID: ";
    cin >> obj.itemPriceId;

    cout << "Enter Item ID: ";
    cin >> itemId;

    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    cout << "Enter Item Name: ";
    getline(cin, itemName);

    cout << "Enter Service ID: ";
    cin >> serviceId;

    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    cout << "Enter Service Name: ";
    getline(cin, serviceName);

    cout << "Enter Price: ";
    cin >> price;

    try
    {
        obj.Item::setId(itemId);
        obj.Service::setId(serviceId);

        obj.itemName = itemName;
        obj.serName = serviceName;

        obj.setPrice(price);

        ofstream fout("Price.txt", ios::app);

        if (!fout)
        {
            cout << "\nFile opening error!";
            return;
        }

        fout << obj.itemPriceId << endl;
        fout << obj.itemId << endl;
        fout << obj.itemName << endl;
        fout << obj.serviceId << endl;
        fout << obj.serName << endl;
        fout << obj.price << endl;

        fout.close();

        cout << "\nPrice inserted successfully!";
    }
    catch (const char *msg)
    {
        cout << "\nError: " << msg;
    }
}

void viewPrice()
{
    ItemPriceMaster obj;
    ifstream fin("Price.txt");
    if (!fin)
    {
        cout << "\nNo Price records found!";
        return;
    }
    cout << "\n========== PRICE RECORDS ==========\n";

    bool found = false;

    while (fin >> obj.itemPriceId)
    {
        fin >> obj.itemId;

        fin.ignore(numeric_limits<streamsize>::max(), '\n');

        if (!getline(fin, obj.itemName))
            break;

        fin >> obj.serviceId;

        fin.ignore(numeric_limits<streamsize>::max(), '\n');

        if (!getline(fin, obj.serName))
            break;

        if (!(fin >> obj.price))
            break;

        obj.display();

        cout << "-----------------------------------\n";

        found = true;
    }

    if (!found)
        cout << "\nNo records available!";

    fin.close();
}

void itemMenu()
{
    int choice;

    do
    {
        cout << "\n\n========== ITEM MENU ==========";
        cout << "\n1. Insert";
        cout << "\n2. View";
        cout << "\n3. Back";

        cout << "\nEnter Choice: ";
        cin >> choice;

        switch (choice)
        {
        case 1:
            insertItem();
            break;

        case 2:
            viewItem();
            break;

        case 3:
            cout << "\nGoing Back...";
            break;

        default:
            cout << "\nInvalid Choice!";
        }

    } while (choice != 3);
}


void priceMenu()
{
    int choice;
    do
    {
        cout << "\n\n========== PRICE MENU ==========";
        cout << "\n1. Insert";
        cout << "\n2. View";
        cout << "\n3. Back";
        cout << "\nEnter Choice: ";
        cin >> choice;
        switch (choice)
        {
        case 1:
            insertPrice();
            break;
        case 2:
            viewPrice();
            break;
        case 3:
            cout << "\nGoing Back...";
            break;
        default:
            cout << "\nInvalid Choice!";
        }
    } while (choice != 3);
}

void serviceMenu()
{
    int choice;
    do
    {
        cout << "\n\n========== SERVICE MENU ==========";
        cout << "\n1. Insert";
        cout << "\n2. View";
        cout << "\n3. Back";
        cout << "\nEnter Choice: ";
        cin >> choice;
        switch (choice)
        {
        case 1:
            insertService();
            break;

        case 2:
            viewService();
            break;

        case 3:
            cout << "\nGoing Back...";
            break;

        default:
            cout << "\nInvalid Choice!";
        }

    } while (choice != 3);
}

int main()
{
    int choice;

    do
    {
        cout << "\n\n================================";
        cout << "\n           MAIN MENU";
        cout << "\n================================";
        cout << "\n1. Item";
        cout << "\n2. Price";
        cout << "\n3. Service";
        cout << "\n4. Back";
        cout << "\n================================";

        cout << "\nEnter Choice: ";
        cin >> choice;

        switch (choice)
        {
        case 1:
            itemMenu();
            break;

        case 2:
            priceMenu();
            break;

        case 3:
            serviceMenu();
            break;

        case 4:
            cout << "\nProgram Closed!";
            break;

        default:
            cout << "\nInvalid Choice!";
        }

    } while (choice != 4);

    return 0;
}
