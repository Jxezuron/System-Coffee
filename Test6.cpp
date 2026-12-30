#include <cctype>       // Character conversion (tolower, toupper)
#include <ctime>        // Current date and time
#include <fstream>      // File input and output (CSV auto-save)
#include <iomanip>      // Format output (setw, setprecision)
#include <iostream>     // Input and output (cin, cout)
#include <limits>       // Input stream limits
#include <map>          // Key-value menu storage
#include <sstream>      // String formatting (ostringstream)
#include <string>       // Use text (string)
#include <vector>       // Dynamic list for receipt items

using namespace std;

/*===================*\
    Struct MenuItem
\*===================*/
struct MenuItem 
{
    string name;
    double priceS;
    double priceM;
    double priceL;
};

/*===================*\
    Struct OrderItem
\*===================*/
struct OrderItem
{
    string id;
    string name;
    string size;
    string sugar;
    double price;
    int quantity;
    double total;
};

/*===================*\
  Struct SessionSale
\*===================*/
struct SessionSale
{
    string session;
    string customerId;
    double unitTotal;
    double discountPercent;
    double grandTotal;
};

/*===================================================*\
            Helper: Safe Integer Input
\*===================================================*/
int Get_Valid_Int(const string& prompt)
{
    int value;
    while (true)
    {
        cout << prompt;
        if (cin >> value)
        {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return value;
        }
        cout << "Invalid input! Please enter a number.\n";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
}

/*===================================================*\
            Helper: Safe Double Input
\*===================================================*/
double Get_Valid_Double(const string& prompt)
{
    double value;
    while (true)
    {
        cout << prompt;
        if (cin >> value)
        {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return value;
        }
        cout << "Invalid input! Please enter a valid number.\n";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
}

/*===================================================*\
            Helper: Lowercase String
\*===================================================*/
string To_Lower(string text)
{
    for (size_t i = 0; i < text.length(); ++i)
    {
        text[i] = static_cast<char>(tolower(static_cast<unsigned char>(text[i])));
    }
    return text;
}

/*===================================================*\
        Helper: Current Date & Time
        Format: M/D/YYYY | HH:MM:SS
\*===================================================*/
string Get_Current_DateTime()
{
    time_t now = time(nullptr);
    tm* ltm = localtime(&now);

    ostringstream oss;
    oss << (ltm->tm_mon + 1) << "/" << ltm->tm_mday << "/" << (1900 + ltm->tm_year)
        << " | "
        << setw(2) << setfill('0') << ltm->tm_hour << ":"
        << setw(2) << setfill('0') << ltm->tm_min << ":"
        << setw(2) << setfill('0') << ltm->tm_sec;
    return oss.str();
}

/*===================================================*\
        Function Select_Session (Manual)
\*===================================================*/
void Select_Session(string& currentSession)
{
    while (true)
    {
        cout << "\n==================== Select Session ====================\n";
        cout << "1. Morning\n";
        cout << "2. Afternoon\n";
        cout << "3. Evening\n";
        cout << "========================================================\n";
        int choice = Get_Valid_Int("Choose session (1-3): ");

        if (choice == 1) { currentSession = "Morning"; break; }
        if (choice == 2) { currentSession = "Afternoon"; break; }
        if (choice == 3) { currentSession = "Evening"; break; }
        cout << "Invalid choice! Please select 1, 2, or 3.\n";
    }
    cout << "Active session set to: " << currentSession << "\n";
}

/*===================================================*\
            Helper: Format Customer ID
\*===================================================*/
string Format_Customer_ID(int customerId)
{
    ostringstream oss;
    oss << "CUS-" << setw(3) << setfill('0') << customerId;
    return oss.str();
}

/*===================================================*\
            Helper: Auto-Save Order to CSV
\*===================================================*/
void Save_Order_To_CSV(const vector<OrderItem>& cart, int customerId, double discountPercent)
{
    const string filename = "sales_history.csv";

    ifstream checkFile(filename);
    bool isEmpty = (!checkFile.is_open() || checkFile.peek() == ifstream::traits_type::eof());
    checkFile.close();

    ofstream outFile(filename, ios::app);
    if (!outFile.is_open())
    {
        cout << "Error: Could not open " << filename << " to save order.\n";
        return;
    }

    if (isEmpty)
    {
        outFile << "Customer_ID,Date_Time,Item_ID,Item_Name,Size,Sugar,Price,Quantity,Item_Total,Discount_Percent,Order_Subtotal,Order_Discount_Amount,Order_Grand_Total\n";
    }

    double subtotal = 0.0;
    for (size_t i = 0; i < cart.size(); ++i)
    {
        subtotal += cart[i].total;
    }
    double discountAmount = subtotal * (discountPercent / 100.0);
    double grandTotal = subtotal - discountAmount;

    string custIdStr = Format_Customer_ID(customerId);
    string dateTimeStr = Get_Current_DateTime();

    outFile << fixed << setprecision(2);
    for (size_t i = 0; i < cart.size(); ++i)
    {
        const OrderItem& item = cart[i];
        outFile << custIdStr << ","
                << "\"" << dateTimeStr << "\","
                << item.id << ","
                << "\"" << item.name << "\","
                << item.size << ","
                << item.sugar << ","
                << item.price << ","
                << item.quantity << ","
                << item.total << ","
                << discountPercent << ","
                << subtotal << ","
                << discountAmount << ","
                << grandTotal << "\n";
    }

    outFile.close();
    cout << "Order auto-saved to " << filename << "!\n";
}

/*===================================================*\
       Helper: Save Session Summary to Excel CSV
\*===================================================*/
void Save_Session_Sale_To_CSV(const SessionSale& sale)
{
    const string filename = "session_sales.csv";

    ifstream checkFile(filename);
    bool isEmpty = (!checkFile.is_open() || checkFile.peek() == ifstream::traits_type::eof());
    checkFile.close();

    ofstream outFile(filename, ios::app);
    if (!outFile.is_open())
    {
        cout << "Error: Could not open " << filename << " to save session sale.\n";
        return;
    }

    if (isEmpty)
    {
        outFile << "Session,ID-CUS,Unit Total ($),Discount (%),Grand Total ($)\n";
    }

    outFile << fixed << setprecision(2);
    outFile << sale.session << ","
            << sale.customerId << ","
            << sale.unitTotal << ","
            << sale.discountPercent << ","
            << sale.grandTotal << "\n";

    outFile.close();
    cout << "Session sale auto-saved to " << filename << "!\n";
}

/*===================================================*\
                Function Apply_Discount
\*===================================================*/
void Apply_Discount(double& discountPercent)
{
    while (true)
    {
        double input = Get_Valid_Double("Enter discount percentage for this order (0 - 100): ");
        if (input >= 0.0 && input <= 100.0)
        {
            discountPercent = input;
            cout << "Discount set to " << discountPercent << "% for this order.\n";
            return;
        }
        cout << "Invalid discount! Please enter a value between 0 and 100.\n";
    }
}

/*===================================================*\
                    Function List_Menu
\*===================================================*/
void List_Menu(string Name_List, int Left_Multi_Equal, int Right_Multi_Equal, int Multi_Equal) 
{
    cout << "\n" << string(Left_Multi_Equal, '=') << " " << Name_List << " " << string(Right_Multi_Equal, '=') << "\n";
    cout << left << "|"
         << setw(10) << "ID"  
         << setw(25) << "Item" 
         << setw(11) << "S" 
         << setw(11) << "M" 
         << setw(11) << "L" << "|" << "\n";
    cout << string(Multi_Equal, '=') << "\n";
}

/*===================================================*\
                    Function List_Receipt
\*===================================================*/
void List_Receipt(string Name_List, int Left_Multi_Equal, int Right_Multi_Equal, int Multi_Equal, int customerId) 
{
    cout << "\n" << string(Left_Multi_Equal, '=') << " " << Name_List << " " << string(Right_Multi_Equal, '=') << "\n";
    cout << left << "| " << setw(82) << ("ID_Customer : " + Format_Customer_ID(customerId)) << "|\n";
    cout << left << "| " << setw(82) << ("Date & Time : " + Get_Current_DateTime()) << "|\n";
    cout << string(Multi_Equal, '=') << "\n";
    cout << left << "|"
         << setw(8)  << "ID"  
         << setw(25) << "Item" 
         << setw(10) << "Size" 
         << setw(10) << "Sugar" 
         << setw(10) << "Price"
         << setw(10) << "Quantity"
         << setw(10) << "Total" << "|" << "\n";
    cout << string(Multi_Equal, '=') << "\n";
}

/*===================================================*\
                    Function List_Option
\*===================================================*/
void List_Option(string Name_List, int Left_Multi_Equal, int Right_Multi_Equal, int Multi_Equal, const string& currentSession) 
{
    cout << "\n" << string(Left_Multi_Equal, '=') << " " << Name_List << " " << string(Right_Multi_Equal, '=') << "\n";
    cout << "Active Session: " << currentSession << "\n";
    cout << string(Multi_Equal, '-') << "\n";
    cout << "1. Order\n";
    cout << "2. View Receipt\n"; 
    cout << "3. Checkout (New Customer)\n"; 
    cout << "4. Apply Discount\n";
    cout << "5. View Session Sales (Excel Report)\n";
    cout << "6. Change Session (Morning / Afternoon / Evening)\n";
    cout << "7.\n";
    cout << "8.\n";
    cout << "9.\n";
    cout << "10.\n";
    cout << "11. Exit System\n";
    cout << string(Multi_Equal, '=') << "\n";
}

/*===================================================*\
                    Function Print_Item
\*===================================================*/
void Print_Item(const map<string, MenuItem>& menu, int Multi_Equal) 
{
    cout << fixed << setprecision(2);
    for (const auto& pair : menu) 
    {
        const string& id = pair.first;
        const MenuItem& item = pair.second;
        cout << left << "|"
             << setw(10) << id 
             << setw(25) << item.name
             << "$" << setw(10) << item.priceS 
             << "$" << setw(10) << item.priceM 
             << "$" << setw(10) << item.priceL << "|" << "\n";
    }
    cout << string(Multi_Equal, '=') << "\n";
}

/*===================================================*\
                    Function Print_Receipt
\*===================================================*/
void Print_Receipt(const vector<OrderItem>& cart, int customerId, double discountPercent)
{
    if (cart.empty())
    {
        cout << "\nYour receipt is empty. Please order an item first.\n";
        return;
    }

    List_Receipt("Receipt", 38, 38, 85, customerId);
    cout << fixed << setprecision(2);

    double subtotal = 0.0;
    for (size_t i = 0; i < cart.size(); ++i)
    {
        const OrderItem& order = cart[i];
        cout << left << "|"
             << setw(8)  << order.id
             << setw(25) << order.name
             << setw(10) << order.size
             << setw(10) << order.sugar
             << "$" << setw(9) << order.price
             << setw(10) << order.quantity
             << "$" << setw(9) << order.total << "|" << "\n";
        subtotal += order.total;
    }

    double discountAmount = subtotal * (discountPercent / 100.0);
    double grandTotal = subtotal - discountAmount;

    ostringstream discLabel;
    discLabel << "Discount (" << discountPercent << "%):";

    cout << string(85, '=') << "\n";
    cout << left << "|"
         << setw(73) << "Subtotal:"
         << "$" << setw(9) << subtotal << "|" << "\n";
    cout << left << "|"
         << setw(73) << discLabel.str()
         << "-$" << setw(8) << discountAmount << "|" << "\n";
    cout << left << "|"
         << setw(73) << "Grand Total:"
         << "$" << setw(9) << grandTotal << "|" << "\n";
    cout << string(85, '=') << "\n";
}

/*===================================================*\
            Function Print_Session_Sales
\*===================================================*/
void Print_Session_Sales(const vector<SessionSale>& sessionSales)
{
    if (sessionSales.empty())
    {
        cout << "\nNo completed sales yet.\n";
        return;
    }

    cout << "\n======================== Session Sales Report ========================\n";
    cout << left << "|"
         << setw(12) << "Session"
         << setw(12) << "ID-CUS"
         << setw(16) << "Unit Total ($)"
         << setw(14) << "Discount (%)"
         << setw(16) << "Grand Total ($)" << "|\n";
    cout << string(72, '=') << "\n";

    cout << fixed << setprecision(2);
    double morningTotal = 0.0, afternoonTotal = 0.0, eveningTotal = 0.0;

    for (size_t i = 0; i < sessionSales.size(); ++i)
    {
        const SessionSale& s = sessionSales[i];
        cout << left << "|"
             << setw(12) << s.session
             << setw(12) << s.customerId
             << setw(16) << s.unitTotal
             << setw(14) << s.discountPercent
             << setw(16) << s.grandTotal << "|\n";

        if (s.session == "Morning") morningTotal += s.grandTotal;
        else if (s.session == "Afternoon") afternoonTotal += s.grandTotal;
        else eveningTotal += s.grandTotal;
    }

    cout << string(72, '=') << "\n";
    cout << "Morning Total   : $" << morningTotal << "\n";
    cout << "Afternoon Total : $" << afternoonTotal << "\n";
    cout << "Evening Total   : $" << eveningTotal << "\n";
    cout << string(72, '=') << "\n";
}

/*===================================================*\
                Function Checkout_Order
\*===================================================*/
void Checkout_Order(vector<OrderItem>& cart, int& customerId, double& discountPercent, vector<SessionSale>& sessionSales, const string& currentSession)
{
    if (cart.empty())
    {
        cout << "\nNo items in cart to checkout.\n";
        return;
    }

    Print_Receipt(cart, customerId, discountPercent);
    Save_Order_To_CSV(cart, customerId, discountPercent);

    double subtotal = 0.0;
    for (size_t i = 0; i < cart.size(); ++i)
    {
        subtotal += cart[i].total;
    }
    double grandTotal = subtotal - (subtotal * (discountPercent / 100.0));

    SessionSale sale;
    sale.session = currentSession;
    sale.customerId = Format_Customer_ID(customerId);
    sale.unitTotal = subtotal;
    sale.discountPercent = discountPercent;
    sale.grandTotal = grandTotal;

    sessionSales.push_back(sale);
    Save_Session_Sale_To_CSV(sale);

    cout << "Order completed for " << sale.customerId << " (" << currentSession << " session)! Thank you!\n";
    cart.clear();
    discountPercent = 0.0;
    customerId++;
    cout << "Next customer ID: " << Format_Customer_ID(customerId) << "\n";
}

/*===================================================*\
                    Function Select_Item
\*===================================================*/
void Select_Item(const map<string, MenuItem>& menu, vector<OrderItem>& cart, bool isDrink)
{
    while (true)
    {
        string id;
        cout << "Enter Item ID to order (or 0 to go back): ";
        cin >> id;
        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        if (id == "0")
        {
            return;
        }

        id = To_Lower(id);
        map<string, MenuItem>::const_iterator it = menu.find(id);
        if (it == menu.end())
        {
            cout << "Invalid Item ID! Please try again.\n";
            continue;
        }

        const MenuItem& selected = it->second;

        // Validate Size
        string sizeInput;
        char sizeChar = ' ';
        double unitPrice = 0.0;
        while (true)
        {
            cout << "Enter Size (S / M / L): ";
            cin >> sizeInput;
            cin.ignore(numeric_limits<streamsize>::max(), '\n');

            if (sizeInput.length() == 1)
            {
                sizeChar = static_cast<char>(toupper(static_cast<unsigned char>(sizeInput[0])));
                if (sizeChar == 'S') { unitPrice = selected.priceS; break; }
                if (sizeChar == 'M') { unitPrice = selected.priceM; break; }
                if (sizeChar == 'L') { unitPrice = selected.priceL; break; }
            }
            cout << "Invalid size! Please enter S, M, or L.\n";
        }

        // Validate Sugar (only for drinks)
        string sugarLevel = "N/A";
        if (isDrink)
        {
            while (true)
            {
                int sugarChoice = Get_Valid_Int("Select Sugar (0, 25, 50, 75, 100): ");
                if (sugarChoice == 0 || sugarChoice == 25 || sugarChoice == 50 ||
                    sugarChoice == 75 || sugarChoice == 100)
                {
                    sugarLevel = to_string(sugarChoice) + "%";
                    break;
                }
                cout << "Invalid sugar level! Choose 0, 25, 50, 75, or 100.\n";
            }
        }

        // Validate Quantity
        int qty = 0;
        while (true)
        {
            qty = Get_Valid_Int("Enter Quantity: ");
            if (qty > 0)
            {
                break;
            }
            cout << "Quantity must be greater than 0.\n";
        }

        string sizeStr(1, sizeChar);

        // Merge with existing cart item if ID, size, and sugar match
        bool merged = false;
        for (size_t i = 0; i < cart.size(); ++i)
        {
            if (cart[i].id == id && cart[i].size == sizeStr && cart[i].sugar == sugarLevel)
            {
                cart[i].quantity += qty;
                cart[i].total = cart[i].price * cart[i].quantity;
                merged = true;
                break;
            }
        }

        if (!merged)
        {
            OrderItem newOrder;
            newOrder.id = id;
            newOrder.name = selected.name;
            newOrder.size = sizeStr;
            newOrder.sugar = sugarLevel;
            newOrder.price = unitPrice;
            newOrder.quantity = qty;
            newOrder.total = unitPrice * qty;
            cart.push_back(newOrder);
        }

        cout << "Added " << qty << "x " << selected.name << " (" << sizeChar << ") to receipt!\n\n";
    }
}

/*===================================================*\
                    Function Hot Coffee
\*===================================================*/
void Hot_Coffee(vector<OrderItem>& cart) 
{
    map<string, MenuItem> hot_coffee = 
    {
        {"h1", {"Hot Espresso", 1.00, 1.50, 2.00}},
        {"h2", {"Hot Latte", 1.00, 1.50, 2.00}},
        {"h3", {"Hot Mocha", 1.25, 1.75, 2.00}},
        {"h4", {"Hot Cappuccino", 1.50, 1.75, 2.00}},
        {"h5", {"Hot Americano", 1.25, 1.75, 2.00}}
    };
    List_Menu("Hot Coffee", 29, 29, 70);
    Print_Item(hot_coffee, 70);
    Select_Item(hot_coffee, cart, true);
}

/*===================================================*\
                    Function Ice Coffee
\*===================================================*/
void Ice_Coffee(vector<OrderItem>& cart) 
{
    map<string, MenuItem> ice_coffee = 
    {
        {"i1", {"Ice Espresso", 1.00, 1.50, 2.00}},
        {"i2", {"Ice Latte", 1.00, 1.50, 2.00}},
        {"i3", {"Ice Mocha", 1.25, 1.75, 2.00}},
        {"i4", {"Ice Cappuccino", 1.50, 1.75, 2.00}},
        {"i5", {"Ice Americano", 1.25, 1.75, 2.00}}
    };
    List_Menu("Ice Coffee", 29, 29, 70);
    Print_Item(ice_coffee, 70);
    Select_Item(ice_coffee, cart, true);
}

/*===================================================*\
                Function Frappe Coffee
\*===================================================*/
void Frappe_Coffee(vector<OrderItem>& cart) 
{
    map<string, MenuItem> frappe_coffee = 
    {
        {"fr1", {"Frappe Espresso", 1.00, 1.50, 2.00}},
        {"fr2", {"Frappe Latte", 1.00, 1.50, 2.00}},
        {"fr3", {"Frappe Mocha", 1.25, 1.75, 2.00}},
        {"fr4", {"Frappe Cappuccino", 1.50, 1.75, 2.00}},
        {"fr5", {"Frappe Americano", 1.25, 1.75, 2.00}}
    };
    List_Menu("Frappe Coffee", 27, 28, 70);
    Print_Item(frappe_coffee, 70);
    Select_Item(frappe_coffee, cart, true);
}

/*===================================================*\
                    Function Fruit Tea
\*===================================================*/
void Fruit_Tea(vector<OrderItem>& cart) 
{
    map<string, MenuItem> fruit_tea = 
    {
        {"ft1", {"Lemon Jasmine Tea", 0.75, 1.00, 1.25}},
        {"ft2", {"Kiwi Fruit Tea", 0.75, 1.00, 1.25}},
        {"ft3", {"Peach Oolong Tea", 0.75, 1.00, 1.25}},
        {"ft4", {"Strawberry Lemon Tea", 0.75, 1.00, 1.25}},
        {"ft5", {"Peach Strawberry Tea", 0.75, 1.00, 1.25}}
    };
    List_Menu("Fruit Tea", 29, 30, 70);
    Print_Item(fruit_tea, 70);
    Select_Item(fruit_tea, cart, true);
}

/*===================================================*\
                    Function Milk Tea
\*===================================================*/
void Milk_Tea(vector<OrderItem>& cart) 
{
    map<string, MenuItem> milk_tea = 
    {
        {"mf1", {"Jasmine Milk Tea", 1.00, 1.50, 2.00}},
        {"mf2", {"Pearl Milk Tea", 1.00, 1.50, 2.00}},
        {"mf3", {"Taro Ball Milk Tea", 1.00, 1.50, 2.00}},
        {"mf4", {"Spring Oolong Milk Tea", 1.00, 1.50, 2.00}},
        {"mf5", {"Matcha Latte", 1.00, 1.50, 2.00}}
    };
    List_Menu("Milk Tea", 30, 30, 70);
    Print_Item(milk_tea, 70);
    Select_Item(milk_tea, cart, true);
}

/*===================================================*\
                    Function Coffee
\*===================================================*/
void Coffee(string Name_List, int Left_Multi_Equal, int Right_Multi_Equal, int Multi_Equal, vector<OrderItem>& cart) 
{
    int choice = 0;
    do
    {
        cout << "\n" << string(Left_Multi_Equal, '=') << " " << Name_List << " " << string(Right_Multi_Equal, '=') << "\n";
        cout << "1. Hot Coffee\n";
        cout << "2. Ice Coffee\n";
        cout << "3. Frappe Coffee\n";
        cout << "4. Back\n";
        cout << string(Multi_Equal, '=') << "\n";
        choice = Get_Valid_Int("Enter your Coffee option: ");

        switch (choice)
        {
            case 1: Hot_Coffee(cart); break;
            case 2: Ice_Coffee(cart); break;
            case 3: Frappe_Coffee(cart); break;
            case 4: break;
            default: cout << "Incorrect choice!\n"; break;
        }
    } 
    while (choice != 4);
}

/*===================================================*\
                    Function Tea
\*===================================================*/
void Tea(string Name_List, int Left_Multi_Equal, int Right_Multi_Equal, int Multi_Equal, vector<OrderItem>& cart)
{
    int choice = 0;
    do
    {
        cout << "\n" << string(Left_Multi_Equal, '=') << " " << Name_List << " " << string(Right_Multi_Equal, '=') << "\n";
        cout << "1. Fruit Tea\n";
        cout << "2. Milk Tea\n";
        cout << "3. Back\n";
        cout << string(Multi_Equal, '=') << "\n";
        choice = Get_Valid_Int("Enter your Tea option: ");

        switch (choice)
        {
            case 1: Fruit_Tea(cart); break;
            case 2: Milk_Tea(cart); break;
            case 3: break;
            default: cout << "Incorrect choice!\n"; break;
        }
    } 
    while (choice != 3);
}

/*===================================================*\
                    Function Drinks
\*===================================================*/
void Drinks(string Name_List, int Left_Multi_Equal, int Right_Multi_Equal, int Multi_Equal, vector<OrderItem>& cart) 
{
    int choice = 0;
    do
    {
        cout << "\n" << string(Left_Multi_Equal, '=') << " " << Name_List << " " << string(Right_Multi_Equal, '=') << "\n";
        cout << "1. Coffee\n";
        cout << "2. Tea\n";
        cout << "3. Back\n";
        cout << string(Multi_Equal, '=') << "\n";
        choice = Get_Valid_Int("Enter your Drinks option: ");

        switch (choice)
        {
            case 1: Coffee("Coffee", 31, 31, 70, cart); break;
            case 2: Tea("Tea", 32, 33, 70, cart); break;
            case 3: break;
            default: cout << "Incorrect choice!\n"; break;
        }
    } 
    while (choice != 3);
}

/*===================================================*\
                    Function Food
\*===================================================*/
void Food(vector<OrderItem>& cart) 
{
    map<string, MenuItem> food = 
    {
        {"f1", {"Pizza", 5.00, 10.00, 15.00}},
        {"f2", {"Burgers", 2.50, 3.50, 4.00}},
        {"f3", {"Tacos", 2.50, 3.50, 4.00}},
        {"f4", {"Sandwiches", 3.00, 4.00, 5.00}},
        {"f5", {"Chicken Nuggets", 3.00, 4.00, 5.00}}
    };
    List_Menu("Food", 32, 32, 70);
    Print_Item(food, 70);
    Select_Item(food, cart, false);
}

/*===================================================*\
                    Function Cake
\*===================================================*/
void Cake(vector<OrderItem>& cart) 
{
    map<string, MenuItem> cake = 
    {
        {"c1", {"Chocolate Cake", 5.00, 10.00, 15.00}},
        {"c2", {"Tiramisu Cake", 5.00, 10.00, 15.00}},
        {"c3", {"Molten Caramel Cake", 5.00, 10.00, 15.00}},
        {"c4", {"Pistachio Cake", 5.00, 10.00, 15.00}},
        {"c5", {"Cheesecake (Classic)", 5.00, 10.00, 15.00}}
    };
    List_Menu("Cake", 32, 32, 70);
    Print_Item(cake, 70);
    Select_Item(cake, cart, false);
}

/*===================================================*\
                    Function Foods
\*===================================================*/
void Foods(string Name_List, int Left_Multi_Equal, int Right_Multi_Equal, int Multi_Equal, vector<OrderItem>& cart) 
{
    int choice = 0;
    do
    {
        cout << "\n" << string(Left_Multi_Equal, '=') << " " << Name_List << " " << string(Right_Multi_Equal, '=') << "\n";
        cout << "1. Food\n";
        cout << "2. Cake\n";
        cout << "3. Back\n";
        cout << string(Multi_Equal, '=') << "\n";
        choice = Get_Valid_Int("Enter your Foods option: ");

        switch (choice)
        {
            case 1: Food(cart); break;
            case 2: Cake(cart); break;
            case 3: break;
            default: cout << "Incorrect choice!\n"; break;
        }
    } 
    while (choice != 3);
}

/*===================================================*\
                    Function Order
\*===================================================*/
void Order(string Name_List, int Left_Multi_Equal, int Right_Multi_Equal, int Multi_Equal, vector<OrderItem>& cart, int& customerId, double& discountPercent, vector<SessionSale>& sessionSales, const string& currentSession) 
{
    int choice = 0;
    do
    {
        cout << "\n" << string(Left_Multi_Equal, '=') << " " << Name_List << " " << string(Right_Multi_Equal, '=') << "\n";
        cout << "Session: " << currentSession
             << " | Customer: " << Format_Customer_ID(customerId) 
             << " | Discount: " << discountPercent << "%\n";
        cout << "1. Foods\n";
        cout << "2. Drinks\n";
        cout << "3. View Receipt\n";
        cout << "4. Apply Discount\n";
        cout << "5. Checkout (New Customer)\n";
        cout << "6. Back\n";
        cout << string(Multi_Equal, '=') << "\n";
        choice = Get_Valid_Int("Enter your Order option: ");

        switch (choice)
        {
            case 1: Foods("Foods", 31, 32, 70, cart); break;
            case 2: Drinks("Drinks", 31, 31, 70, cart); break;
            case 3: Print_Receipt(cart, customerId, discountPercent); break;
            case 4: Apply_Discount(discountPercent); break;
            case 5: Checkout_Order(cart, customerId, discountPercent, sessionSales, currentSession); break;
            case 6: break;
            default: cout << "Incorrect choice!\n"; break;
        }
    } 
    while (choice != 6);
}

/*===================================================*\
                        Main
\*===================================================*/
int main() 
{
    vector<OrderItem> cart;
    vector<SessionSale> sessionSales;
    string currentSession;
    int customerId = 1;
    double discountPercent = 0.0;
    int choice = 0;

    // Cashier selects initial session at startup
    Select_Session(currentSession);

    do      
    {
        List_Option("System Management Coffee", 22, 22, 70, currentSession);
        choice = Get_Valid_Int("Enter your choice: ");

        switch (choice) 
        {
            case 1: Order("Order", 31, 32, 70, cart, customerId, discountPercent, sessionSales, currentSession); break;
            case 2: Print_Receipt(cart, customerId, discountPercent); break;
            case 3: Checkout_Order(cart, customerId, discountPercent, sessionSales, currentSession); break;
            case 4: Apply_Discount(discountPercent); break;
            case 5: Print_Session_Sales(sessionSales); break;
            case 6: Select_Session(currentSession); break;
            case 11: cout << "Exit successful!\n"; break;
            default: cout << "Incorrect choice!\n"; break;
        }
    }
    while (choice != 11);

    return 0;
}