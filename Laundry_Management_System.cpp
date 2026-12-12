#include <iostream>
#include <fstream>
#include <string>
#include <iomanip>
using namespace std;

const int MAX = 100;      
const double GST_PERCENT = 18;       
const double DISCOUNT_PERCENT = 10;  
const int MAXITEMS = 10;

template <class T>
T readNumber(const char *msg)
{
    T x;
    cout << msg;

    if (!(cin >> x))
    {
        cin.clear();
        cin.ignore(1000, '\n');
        throw "Please enter a number only";
    }

    cin.ignore(1000, '\n');
    return x;
}

bool onlyDigits(const string &s, int len)
{
    if ((int)s.length() != len) return false;
    for (int i = 0; i < len; i++)
        if (s[i] < '0' || s[i] > '9') return false;
    return true;
}

void readDate(const char *msg, string &buf)
{
    const int LAST_ALLOWED_YEAR = 2026;  

    while (true)
    {
        cout << msg;
        getline(cin, buf);

        bool valid = true;

        if (buf.length() != 10 || buf[2] != '-' || buf[5] != '-')
            valid = false;

        for (int i = 0; i < 10 && valid; i++)
            if (i != 2 && i != 5 && (buf[i] < '0' || buf[i] > '9'))
                valid = false;

        if (valid)
        {
            int d = (buf[0] - '0') * 10 + (buf[1] - '0');
            int m = (buf[3] - '0') * 10 + (buf[4] - '0');
            int y = (buf[6] - '0') * 1000 + (buf[7] - '0') * 100
                  + (buf[8] - '0') * 10 + (buf[9] - '0');

            if (m < 1 || m > 12 || d < 1 || y < 1 || y > LAST_ALLOWED_YEAR)
                valid = false;
            else
            {
                int days[12] = {31, 28, 31, 30, 31, 30,
                                31, 31, 30, 31, 30, 31};

                if ((y % 4 == 0 && y % 100 != 0) || y % 400 == 0)
                    days[1] = 29;

                if (d > days[m - 1])
                    valid = false;
            }
        }

        if (valid)
            break;

        cout << "Invalid date! Enter a valid date as DD-MM-YYYY.\n";
    }
}

double readSalary(const char *msg)
{
    string temp;
    while (true)
    {
        cout << msg;
        getline(cin, temp);

        int len = (int)temp.length();
        bool ok = (len <= 8);
        int dotCount = 0;

        for (int i = 0; i < len; i++)
        {
            if (temp[i] == '.')
                dotCount++;
            else if (temp[i] < '0' || temp[i] > '9')
                ok = false;
        }

        if (ok && dotCount <= 1)
            return stod(temp);

        cout << "Invalid salary! \n Enter exactly 8 characters with digits and at most one decimal point.\n";
    }
}

class Person
{
public:
    string name;
    string phone;
    string email;
    string street;

public:
    Person()
    {
        name = "";
        phone = "";
        email = "";
        street = "";
    }
    Person(const string &n, const string &p, const string &e, const string &s)
    {
        name = n;
        phone = p;
        email = e;
        street = s;
    }
    Person(const Person &p)
    {
        name = p.name;
        phone = p.phone;
        email = p.email;
        street = p.street;
    }
    Person &operator=(const Person &p)
    {
        if (this != &p)
        {
            name = p.name;
            phone = p.phone;
            email = p.email;
            street = p.street;
        }
        return *this;
    }
    const string &getName() const { return name; }
    const string &getPhone() const { return phone; }

    void inputPersonData()
    {
        string temp;

        cout << "Enter name   : ";
        getline(cin, temp);
        name = temp;

        while (true)
        {
            cout << "Enter phone (exactly 10 digits): ";
            getline(cin, temp);
            if (onlyDigits(temp, 10))
            {
                phone = temp;
                break;
            }
            cout << "Invalid phone number! \n Enter exactly 10 numeric digits.\n";
        }
        cout << "Enter email  : ";
        getline(cin, temp);
        email = temp;
        cout << "Enter street : ";
        getline(cin, temp);
        street = temp;
    }
    virtual void display() const = 0;
    virtual string getRole() const = 0;
    virtual void input() = 0;

    friend ostream &operator<<(ostream &out, const Person &p)
    {
        p.display();
        return out;
    }
    friend istream &operator>>(istream &in, Person &p)
    {
        p.input();
        return in;
    }
};

class Customer : virtual public Person
{
public:
    int cusId;
    string city;
public:
    static int customerCount;
    Customer()
    {
        cusId = 0;
        city = "";
    }
    Customer(int id, const string &n, const string &p, const string &e, const string &s, const string &c)
        : Person(n, p, e, s)
    {
        cusId = id;
        city = c;
    }
    Customer(const Customer &c) : Person(c)
    {
        cusId = c.cusId;
        city = c.city;
    }
    Customer &operator=(const Customer &c)
    {
        if (this != &c)
        {
            Person::operator=(c);
            cusId = c.cusId;
            city = c.city;
        }
        return *this;
    }
    void setId(int id) { cusId = id; }
    int getId() const { return cusId; }
    string getRole() const { return "Customer"; }
    static int getCustomerCount() { return customerCount; }

    void input()
    {
        inputPersonData();
        string temp;
        cout << "Enter city   : ";
        getline(cin, temp);
        city = temp;
    }
    void display() const
    {
        cout << "Customer ID: C" << (cusId < 100 ? (cusId < 10 ? "00" : "0") : "") << cusId << " | Name: " << name << " | Phone: " << phone
             << " | Email: " << email << " | Street: " << street << " | City: " << city << endl;
    }
    bool operator==(const Customer &c) const { return cusId == c.cusId; }

};
int Customer::customerCount = 0;

class Employee : virtual public Person
{
public:
    int empId;
    string adharNumber;
    string designation;
    double salary;

public:
    Employee()
    {
        empId = 0;
        adharNumber = "";
        designation = "";
        salary = 0;
    }
    Employee(int id, const string &n, const string &p, const string &e, const string &s,
             const string &adhar,const string &desig, double sal)
        : Person(n, p, e, s)
    {
        empId = id;
        adharNumber = adhar;
        designation = desig;
        salary = sal;
    }
    Employee(const Employee &e) : Person(e)
    {
        empId = e.empId;
        adharNumber = e.adharNumber;
        designation = e.designation;
        salary = e.salary;
    }
    Employee &operator=(const Employee &e)
    {
        if (this != &e)
        {
            Person::operator=(e);
            empId = e.empId;
            adharNumber = e.adharNumber;
            designation = e.designation;
            salary = e.salary;
        }
        return *this;
    }
    void setId(int id) { empId = id; }
    int getId() const { return empId; }
    string getRole() const { return "Employee"; }
    void setSalary(double s)
    {
        if (s < 0)
            throw "Salary cannot be negative";
        salary = s;
    }

    void input()
    {
        inputPersonData();
        string temp;
        while (true)
        {
            cout << "Enter adhar number (exactly 12 digits): ";
            getline(cin, temp);

            if (onlyDigits(temp, 12))
            {
                adharNumber = temp;
                break;
            }

            cout << "Invalid Aadhaar number! \nEnter exactly 12 numeric digits.\n";
        }
        cout << "Enter designation  : ";
        getline(cin, temp);
        designation = temp;
        setSalary(readSalary("Enter salary : "));
    }
    void display() const
    {
        cout << "Employee ID: E" << (empId < 10 ? "0" : "") << empId << " | Name: " << name << " | Phone: " << phone
             << " | Email: " << email << " | Street: " << street << endl
             << "      Adhar: " << adharNumber << " | Designation: " << designation << " | Salary: " << salary << endl;
    }
};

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
 
    virtual int getId() const { return itemId; }
    const string &getItemName() const { return itemName; }

    virtual void display() const
    {
        cout << "Item ID: " << itemId << " | Name: " << itemName<<  endl;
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

    virtual int getId() const { return serviceId; }
    const string &getSerName() const { return serName; }

    virtual void display() const
    {
        cout << "Service ID: " << serviceId << " | Name: " << serName <<  endl;
    }
};

class ItemPriceMaster : public Item, public Service
{
public:
    int itemPriceId;
    double price;

    ItemPriceMaster()
    {
        itemPriceId = 0;
        price = 0;
    }

    int getId() const { return itemPriceId; }
    double getPrice() const { return price; }
    bool matches(int iId, int sId) const
    {
        return itemId == iId && serviceId == sId;
    }
    void display() const
    {
        cout << "Price ID: " << itemPriceId
             << " | Price: " << price << endl;

        Item::display();
        Service::display();
    }
};

void printText(const string &s, int w, bool alignRight = false)
{
    if (alignRight)
        cout << right;
    else
        cout << left;
    cout.width(w);
    cout << s;
}

void printNum(double v, int w)
{
    cout << right;
    cout.width(w);
    cout << v;
}

void printMoney(double v, int w)
{
    cout << right << fixed << setprecision(2) << setw(w) << v;
    cout.unsetf(ios::fixed);
    cout.precision(6);
}

class OrderMaster
{
public:
    int orderId;
    int cusId;
    string orderDate;
    double totalAmount;

    int orderItemId[MAXITEMS];
    int itemId[MAXITEMS];
    string itemName[MAXITEMS];
    int serviceId[MAXITEMS];
    string serName[MAXITEMS];
    double price[MAXITEMS];
    int quantity[MAXITEMS];
    int itemCount;

    OrderMaster()
    {
        orderId = cusId = 0;
        orderDate = "";
        totalAmount = 0;
        itemCount = 0;
    }

    OrderMaster(int oId, int cId)
    {
        orderId = oId;
        cusId = cId;
        orderDate = "";
        totalAmount = 0;
        itemCount = 0;
    }

    int getId() const { return orderId; }
    int getCusId() const { return cusId; }
    const string &getDate() const { return orderDate; }
    double getTotal() const { return totalAmount; }
    int getItemCount() const { return itemCount; }

    void setDate(const string &d)
    {
        orderDate = d;
    }

    void addItem(const ItemPriceMaster &p, int qty)
    {
        if (itemCount >= MAXITEMS)
            throw "Order is full (maximum 10 items)";

        if (qty <= 0)
            throw "Quantity must be greater than zero";

        int i = itemCount;

        orderItemId[i] = orderId * 100 + i + 1;
        itemId[i] = p.itemId;
        itemName[i] = p.itemName;
        serviceId[i] = p.serviceId;
        serName[i] = p.serName;
        price[i] = p.getPrice();
        quantity[i] = qty;

        itemCount++;
        totalAmount = calculateTotal();
    }

    double getSubtotal(int i) const
    {
        return quantity[i] * price[i];
    }

    double calculateTotal() const
    {
        double total = 0;

        for (int i = 0; i < itemCount; i++)
            total += getSubtotal(i);

        return total;
    }

    void display() const
    {
        cout << "Order ID: " << orderId
             << " | Date: " << orderDate
             << " | Customer ID: " << cusId
             << " | Items: " << itemCount
             << " | Total: " << totalAmount << endl;
    }

    void printSummary() const
    {
        cout << "\n----- Order " << orderId << " (" << orderDate
             << ") : clothes -----" << endl;

        printText("Cloth", 16);
        cout << "  ";
        printText("Qty", 5, true);
        cout << "  ";
        printText("Service", 16);
        cout << endl;

        for (int i = 0; i < itemCount; i++)
        {
            printText(itemName[i], 16);
            cout << "  ";
            printNum(quantity[i], 5);
            cout << "  ";
            printText(serName[i], 16);
            cout << endl;
        }
    }

    void printLines() const
    {
        cout << "Order ID: " << orderId
             << " | Date: " << orderDate << endl;

        printText("Line", 6, true); cout << "  ";
        printText("Item", 14); cout << "  ";
        printText("Service", 16); cout << "  ";
        printText("Qty", 5, true); cout << "  ";
        printText("Rate", 9, true); cout << "  ";
        printText("Amount", 10, true);
        cout << endl;

        for (int i = 0; i < itemCount; i++)
        {
            printNum(orderItemId[i], 6); cout << "  ";
            printText(itemName[i], 14); cout << "  ";
            printText(serName[i], 16); cout << "  ";
            printNum(quantity[i], 5); cout << "  ";
            printNum(price[i], 9); cout << "  ";
            printNum(getSubtotal(i), 10);
            cout << endl;
        }

        cout << "Order total: " << totalAmount << endl;
    }

    OrderMaster &operator+=(const ItemPriceMaster &p)
    {
        addItem(p, 1);
        return *this;
    }

    bool operator>(const OrderMaster &o) const
    {
        return totalAmount > o.totalAmount;
    }

    bool operator<(const OrderMaster &o) const
    {
        return totalAmount < o.totalAmount;
    }

    friend ostream &operator<<(ostream &out, const OrderMaster &o)
    {
        out << "Order " << o.orderId << " on " << o.orderDate
            << " (Total " << o.totalAmount << ")";
        return out;
    }
};

template <class T>
int searchById(T arr[], int count, int id)
{
    for (int i = 0; i < count; i++)
        if (arr[i].getId() == id)
            return i;
    return -1;
}

template <class T>
void showAll(T arr[], int count)
{
    if (count == 0)
    {
        cout << "No records found." << endl;
        return;
    }
    for (int i = 0; i < count; i++)
        arr[i].display();
}

template <class T>
void searchRecord(T arr[], int count)
{
    int id = readNumber<int>("Enter ID to search: ");
    int pos = searchById(arr, count, id);
    if (pos == -1)
        throw "Record not found";
    cout << "Record found:" << endl;
    arr[pos].display();
}

Customer customers[MAX];                 int nCustomers = 0;
Employee employees[MAX];                 int nEmployees = 0;
Item items[MAX];                         int nItems = 0;
Service services[MAX];                   int nServices = 0;
ItemPriceMaster prices[MAX];             int nPrices = 0;
OrderMaster orders[MAX];                 int nOrders = 0;


void writeCustomerFile()
{
    fstream f;
    f.open("customer.txt", ios::out);
    for (int i = 0; i < nCustomers; i++)
        f << customers[i].cusId << endl << customers[i].name << endl
          << customers[i].phone << endl << customers[i].email << endl
          << customers[i].street << endl << customers[i].city << endl;
    f.close();
}

void writeEmployeeFile()
{
    fstream f;
    f.open("employee.txt", ios::out);
    for (int i = 0; i < nEmployees; i++)
        f << employees[i].empId << endl << employees[i].name << endl << employees[i].phone << endl
          << employees[i].email << endl << employees[i].street << endl << employees[i].adharNumber << endl
          << employees[i].designation << endl << employees[i].salary << endl;
    f.close();
}

void writeOrderFile()
{
    fstream f;
    f.open("order.txt", ios::out);
    if (!f)
        throw "Unable to open order.txt for writing";

    for (int i = 0; i < nOrders; i++)
    {
        f << orders[i].orderId << " " << orders[i].cusId << " "
          << orders[i].totalAmount << " " << orders[i].itemCount << endl;
        f << orders[i].orderDate << endl;

        for (int j = 0; j < orders[i].itemCount; j++)
        {
            f << orders[i].orderItemId[j] << " " << orders[i].itemId[j] << " "
              << orders[i].serviceId[j] << " " << orders[i].price[j] << " "
              << orders[i].quantity[j] << endl;
            f << orders[i].itemName[j] << endl;
            f << orders[i].serName[j] << endl;
        }
    }
    f.close();
}

void readCustomerFile()
{
    fstream f;
    f.open("customer.txt", ios::in);
    if (f)
    {
        while (nCustomers < MAX && (f >> customers[nCustomers].cusId))
        {
            f.ignore(1000, '\n');
            getline(f, customers[nCustomers].name);
            getline(f, customers[nCustomers].phone);
            getline(f, customers[nCustomers].email);
            getline(f, customers[nCustomers].street);
            getline(f, customers[nCustomers].city);
            nCustomers++;
        }
        f.close();
    }
    Customer::customerCount = nCustomers;
}

void readEmployeeFile()
{
    fstream f;
    f.open("employee.txt", ios::in);
    if (f)
    {
        while (nEmployees < MAX && (f >> employees[nEmployees].empId))
        {
            f.ignore(1000, '\n');
            getline(f, employees[nEmployees].name);
            getline(f, employees[nEmployees].phone);
            getline(f, employees[nEmployees].email);
            getline(f, employees[nEmployees].street);
            getline(f, employees[nEmployees].adharNumber);
            getline(f, employees[nEmployees].designation);
            f >> employees[nEmployees].salary;
            f.ignore(1000, '\n');
            nEmployees++;
        }
        f.close();
    }
}

void readItemFile()
{
    nItems = 0;
    fstream f;
    f.open("Item.txt", ios::in);
    if (f)
    {
        while (nItems < MAX && (f >> items[nItems].itemId))
        {
            f.ignore(1000, '\n');
            getline(f, items[nItems].itemName);
            nItems++;
        }
        f.close();
    }
}

void readServiceFile()
{
    nServices = 0;
    fstream f;
    f.open("Service.txt", ios::in);
    if (f)
    {
        while (nServices < MAX && (f >> services[nServices].serviceId))
        {
            f.ignore();
            getline(f, services[nServices].serName);
            nServices++;
        }
        f.close();
    }
}

void readPriceFile()
{
    fstream f;
    f.open("Price.txt", ios::in);

    if (!f)
        throw "Unable to open Price.txt";

    nPrices = 0;

    while (nPrices < MAX &&
           (f >> prices[nPrices].itemPriceId))
    {
        if (!(f >> prices[nPrices].itemId))
        {
            f.close();
            throw "Invalid item ID in Price.txt";
        }

        f.ignore(1000, '\n');
        if (!getline(f, prices[nPrices].itemName))
        {
            f.close();
            throw "Invalid item name in Price.txt";
        }

        if (!(f >> prices[nPrices].serviceId))
        {
            f.close();
            throw "Invalid service ID in Price.txt";
        }

        f.ignore(1000, '\n');
        if (!getline(f, prices[nPrices].serName))
        {
            f.close();
            throw "Invalid service name in Price.txt";
        }

        if (!(f >> prices[nPrices].price))
        {
            f.close();
            throw "Invalid price in Price.txt";
        }

        f.ignore(1000, '\n');

        if (prices[nPrices].price < 0)
        {
            f.close();
            throw "Price cannot be negative in Price.txt";
        }

        nPrices++;
    }

    f.close();

    if (nPrices == 0)
        throw "No price records found in Price.txt";

    cout << nPrices << " price records loaded successfully." << endl;
}

void readOrderFile()
{
    fstream f;
    f.open("order.txt", ios::in);

    if (f)
    {
        while (nOrders < MAX &&
               (f >> orders[nOrders].orderId))
        {
            f >> orders[nOrders].cusId;
            f >> orders[nOrders].totalAmount;
            f >> orders[nOrders].itemCount;

            if (orders[nOrders].itemCount < 0 ||
                orders[nOrders].itemCount > MAXITEMS)
            {
                f.close();
                throw "Invalid item count in order.txt";
            }

            f.ignore();
            getline(f, orders[nOrders].orderDate);

            for (int j = 0; j < orders[nOrders].itemCount; j++)
            {
                f >> orders[nOrders].orderItemId[j];
                f >> orders[nOrders].itemId[j];
                f >> orders[nOrders].serviceId[j];
                f >> orders[nOrders].price[j];
                f >> orders[nOrders].quantity[j];

                f.ignore();
                getline(f, orders[nOrders].itemName[j]);
                getline(f, orders[nOrders].serName[j]);
            }

            nOrders++;
        }

        f.close();
    }
}

void customerMenu()
{
    int choice = -1;
    while (choice != 0)
    {
        cout << "\n--- CUSTOMER MENU ---\n1. Add customer\n2. View all customers\n"
                "3. Search customer by ID\n4. Delete customer\n0. Back\n";
        try
        {
            choice = readNumber<int>("Enter choice: ");
            if (choice == 1)
            {
                cout << "Existing customers: " << nCustomers<<endl
                     << " | Customer ID format: Cxxx (example: C001). Enter numeric part only.\n";
                if (nCustomers >= MAX)
                    throw "Customer list is full";

                int id = readNumber<int>("Enter customer ID number (e.g. 1 for C001): ");
                if (searchById(customers, nCustomers, id) != -1)
                    throw "This customer ID already exists";
                Customer obj;
                obj.setId(id);
                obj.input();
                customers[nCustomers] = obj;
                nCustomers++;
                Customer::customerCount = nCustomers;
                cout << "Customer added. Total customers: " << nCustomers << endl;
                writeCustomerFile();

            }
            else if (choice == 2)
            {
                showAll(customers, nCustomers);
                cout << "Total customers: " << Customer::getCustomerCount() << endl;
            }
            else if (choice == 3)
                searchRecord(customers, nCustomers);
            else if (choice == 4)
            {
                int id = readNumber<int>("Enter customer ID number to delete: ");
                int pos = searchById(customers, nCustomers, id);
                if (pos == -1)
                    throw "Customer not found";
                for (int i = pos; i < nCustomers - 1; i++)
                    customers[i] = customers[i + 1];
                nCustomers--;
                Customer::customerCount = nCustomers;
                cout << "Customers remaining: " << nCustomers << endl;
                writeCustomerFile();

            }
            else if (choice != 0)
                cout << "Wrong choice!" << endl;
        }
        catch (const char *msg)
        {
            cout << "Error: " << msg << endl;
        }
    }
}

void addEmployee()
{
    if (nEmployees >= MAX)
        throw "Employee list is full";
    cout << "Existing employees: " << nEmployees
         << " \nEmployee ID format: Exx (example: E01). Enter numeric part only.\n";
    int id = readNumber<int>("Enter employee ID number (e.g. 1 for E01): ");
    if (searchById(employees, nEmployees, id) != -1)
        throw "This employee ID already exists";
    Employee e;
    e.setId(id);
    cin >> e;
    employees[nEmployees] = e;
    nEmployees++;
    cout << "Employee added. Total employees: " << nEmployees << endl;
    writeEmployeeFile();

}

void employeeMenu()
{
    int choice = -1;
    while (choice != 0)
    {
        cout << "\n--- EMPLOYEE MENU ---\n1. Add employee\n2. View all employees\n"
                "3. Search employee by ID\n4. Delete employee\n0. Back\n";
        try
        {
            choice = readNumber<int>("Enter choice: ");
            if (choice == 1)
                addEmployee();
            else if (choice == 2)
                showAll(employees, nEmployees);
            else if (choice == 3)
                searchRecord(employees, nEmployees);
            else if (choice == 4)
            {
                int id = readNumber<int>("Enter employee ID number to delete: ");
                int pos = searchById(employees, nEmployees, id);
                if (pos == -1)
                    throw "Employee not found";
                for (int i = pos; i < nEmployees - 1; i++)
                    employees[i] = employees[i + 1];
                nEmployees--;
                cout << "Employees remaining: " << nEmployees << endl;
    writeEmployeeFile();

            }
            else if (choice != 0)
                cout << "Wrong choice!" << endl;
        }
        catch (const char *msg)
        {
            cout << "Error: " << msg << endl;
        }
    }
}

int findPrice(int itemId, int serviceId)
{
    for (int i = 0; i < nPrices; i++)
        if (prices[i].matches(itemId, serviceId))
            return i;
    return -1;
}

void addItemsToOrder(OrderMaster &o)
{
    cout << "\n----- Clothes list -----" << endl;
    showAll(items, nItems);

    int itemId = -1;
    while (itemId != 0)
    {
        if (o.getItemCount() >= MAXITEMS)
        {
            cout << "Order is full (maximum " << MAXITEMS << " items)." << endl;
            break;
        }
        try
        {
            itemId = readNumber<int>("\nEnter cloth (item) ID (0 to finish): ");
            if (itemId != 0)
            {
                if (searchById(items, nItems, itemId) == -1)
                    throw "Item ID not found";

                int qty = readNumber<int>("Enter quantity: ");
                if (qty <= 0)
                    throw "Quantity must be greater than zero";

                cout << "----- Services -----" << endl;
                showAll(services, nServices);

                int pp = -1;
                bool cancelled = false;
                while (pp == -1 && !cancelled)
                {
                    try
                    {
                        int serId = readNumber<int>("Enter service ID (0 to cancel this cloth): ");
                        if (serId == 0)
                            cancelled = true;
                        else
                        {
                            if (searchById(services, nServices, serId) == -1)
                                throw "Service ID not found";

                            pp = findPrice(itemId, serId);
                            if (pp == -1)
                                throw "No price is set for this item and service";
                        }
                    }
                    catch (const char *msg)
                    {
                        cout << "Error: " << msg << ". Enter the service ID again." << endl;
                    }
                }

                if (cancelled)
                    cout << "This cloth was not added." << endl;
                else
                {
                    o.addItem(prices[pp], qty);
                    cout << "Added: " << prices[pp].getItemName() << " | Qty: " << qty
                         << " | Service: " << prices[pp].getSerName() << endl;
                }
            }
        }
        catch (const char *msg)
        {
            cout << "Error: " << msg << endl;
        }
    }
}

void createOrder()
{
    if (nOrders >= MAX)
        throw "Order list is full";
    if (nPrices == 0)
        throw "No item prices found in master data";

    int cusId = readNumber<int>("Enter customer ID: ");
    int c = searchById(customers, nCustomers, cusId);
    if (c == -1)
        throw "Customer ID not found";

    int orderId = readNumber<int>("Enter order ID: ");
    if (orderId <= 0)
        throw "Order ID must be greater than zero";
    if (searchById(orders, nOrders, orderId) != -1)
        throw "This order ID already exists";

    string date;
    readDate("Enter order date (DD-MM-YYYY): ", date);

    OrderMaster o(orderId, cusId);
    o.setDate(date);
    cout << "Customer : " << customers[c].getName() << endl;
    cout << "Order ID : " << o.getId() << endl;
    cout << "Date     : " << o.getDate() << endl;

    addItemsToOrder(o);

    if (o.getItemCount() == 0)
        throw "An order must have at least one item (order not saved)";

    orders[nOrders] = o;
    nOrders++;
    cout << "Order created. Your Order ID is " << o.getId() << endl;
    orders[nOrders - 1].printSummary();
                writeOrderFile();

}

void orderMenu()
{
    int choice = -1;
    while (choice != 0)
    {
        cout << "\n--- ORDER MENU ---\n1. Create new order\n2. View all orders\n"
                "3. Search order by ID\n4. Delete whole order\n0. Back\n";
        try
        {
            choice = readNumber<int>("Enter choice: ");
            if (choice == 1)
                createOrder();
            else if (choice == 2)
                showAll(orders, nOrders);
            else if (choice == 3)
            {
                int pos = searchById(orders, nOrders, readNumber<int>("Enter order ID: "));
                if (pos == -1)
                    throw "Order not found";
                orders[pos].printSummary();
            }
            else if (choice == 4)
            {
                int pos = searchById(orders, nOrders, readNumber<int>("Enter order ID to delete: "));
                if (pos == -1)
                    throw "Order not found";
                for (int i = pos; i < nOrders - 1; i++)
                    orders[i] = orders[i + 1];
                nOrders--;
                cout << "Order deleted. Orders remaining: " << nOrders << endl;
                writeOrderFile();

            }
            else if (choice != 0)
                cout << "Wrong choice!" << endl;
        }
        catch (const char *msg)
        {
            cout << "Error: " << msg << endl;
        }
    }
}

void customerBill()
{
    int cusId = readNumber<int>("Enter customer ID: ");
    int c = searchById(customers, nCustomers, cusId);
    if (c == -1)
        throw "Customer ID not found";

    string date;
    readDate("Enter date of the bill (DD-MM-YYYY): ", date);

    int orderCount = 0;
    double total = 0;
    for (int i = 0; i < nOrders; i++)
        if (orders[i].getCusId() == cusId && orders[i].getDate() == date)
        {
            orderCount++;
            total = total + orders[i].getTotal();
        }
    if (orderCount == 0)
        throw "No orders found for this customer on this date";

    cout << "\n==============================================================" << endl;
    cout << "              LAUNDRY & DRY CLEANING - FINAL BILL" << endl;
    cout << "==============================================================" << endl;
    cout << "Customer ID : " << cusId << endl;
    cout << "Customer    : " << customers[c].getName() << endl;
    cout << "Phone       : " << customers[c].getPhone() << endl;
    cout << "Bill date   : " << date << endl;
    cout << "Total orders: " << orderCount << endl;

    for (int i = 0; i < nOrders; i++)
        if (orders[i].getCusId() == cusId && orders[i].getDate() == date)
        {
            cout << "--------------------------------------------------------------" << endl;
            orders[i].printLines();
        }

    double gstAmount = total * GST_PERCENT / 100;
    double totalWithGst = total + gstAmount;
    double discountAmount = totalWithGst * DISCOUNT_PERCENT / 100;
    double finalAmount = totalWithGst - discountAmount;

    cout << "==============================================================" << endl;
    cout << "GST percentage       : " << GST_PERCENT << " %" << endl;
    cout << "Discount percentage  : " << DISCOUNT_PERCENT << " %" << endl;
    cout << "--------------------------------------------------------------" << endl;
    printText("Total amount", 24);      cout << ":   ";  printMoney(total, 12);         cout << endl;
    printText("GST", 24);               cout << ": + ";  printMoney(gstAmount, 12);     cout << "   (" << GST_PERCENT << " %)" << endl;
    printText("Total with GST", 24);    cout << ":   ";  printMoney(totalWithGst, 12);  cout << endl;
    printText("Discount", 24);          cout << ": - ";  printMoney(discountAmount, 12); cout << "   (" << DISCOUNT_PERCENT << " %)" << endl;
    cout << "--------------------------------------------------------------" << endl;
    printText("FINAL AMOUNT TO PAY", 24); cout << ":   "; printMoney(finalAmount, 12); cout << endl;
    cout << "==============================================================" << endl;
    cout << "                  Thank you! Visit again." << endl;
    cout << "==============================================================" << endl;
}

int main()
{
     try
    {
        readCustomerFile();
        readEmployeeFile();
        readItemFile();
        readServiceFile();
        readPriceFile();
        readOrderFile();
    }
    catch (const char *msg)
    {
        cout << "\nFile Loading Error: " << msg << endl;
        cout << "Please check your order.txt file.\n";
    }

    int choice = -1;
    while (choice != 0)
    {
        cout << "\n=========================================" << endl;
        cout << "  LAUNDRY & DRY CLEANING MANAGEMENT SYSTEM" << endl;
        cout << "=========================================" << endl;
        cout << "1. Customer\n2. Employee\n3. Orders\n"
                "4. Bill (customer and date wise, with GST and discount)\n0. Save and Exit\n";
        try
        {
            choice = readNumber<int>("Enter choice: ");
            switch (choice)
            {
                case 1:
                    customerMenu();
                    break;
                case 2:
                    employeeMenu();
                    break;
                case 3:
                    orderMenu();
                    break;
                case 4:
                    customerBill();
                    break;
                case 0:
                    break;
                default:
                    cout << "Wrong choice!" << endl;
            }
        }
        catch (const char *msg)
        {
            cout << "Error: " << msg << endl;
        }
    }
    cout << "Data saved. Thank you!" << endl;
    return 0;
}