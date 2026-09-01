#include <iostream>
#include <iomanip>
#include <string>

using namespace std;

double reorderCost(int qty, double unitPrice)
{
    return qty * unitPrice;
}


double reorderCost(double qty, double unitPrice)
{
    return qty * unitPrice;
}


double reorderCost(int qty, double unitPrice, double taxRate)
{
    double cost = qty * unitPrice;
    double tax = cost * taxRate / 100.0;

    return cost + tax;
}



double applyDiscount(double price, double discountPercent = 10.0)
{
    double discount = price * discountPercent / 100.0;

    return price - discount;
}


class Product
{
private:

    int productId;
    string name;
    double price;
    int quantity;


public:


    Product()
    {
        productId = 0;
        name = "";
        price = 0.0;
        quantity = 0;
    }


    void acceptDetails()
    {
        cout << "Enter Product ID: ";
        cin >> productId;

        // Clear newline left by cin
        cin.ignore();

        cout << "Enter Product Name: ";
        getline(cin, name);

        cout << "Enter Price: ";
        cin >> price;

        cout << "Enter Quantity: ";
        cin >> quantity;
    }


    void displayDetails() const
    {
        cout << left
             << setw(8) << productId
             << setw(20) << name
             << right
             << setw(12) << fixed << setprecision(2)
             << price
             << setw(8) << quantity
             << setw(15) << totalValue();

        cout << endl;
    }



    double totalValue() const
    {
        return price * quantity;
    }


    bool isLowStock(int threshold) const
    {
        return quantity < threshold;
    }



    string getName() const
    {
        return name;
    }
};


int main()
{
   

    Product products[5];


    cout << "========================================" << endl;
    cout << "       ENTER PRODUCT DETAILS" << endl;
    cout << "========================================" << endl;


    for (int i = 0; i < 5; i++)
    {
        cout << "\n--- Product " << i + 1 << " ---" << endl;

        products[i].acceptDetails();
    }


    cout << "\n\n========================================" << endl;
    cout << "          INVENTORY REPORT" << endl;
    cout << "========================================" << endl;

    cout << left
         << setw(8) << "ID"
         << setw(20) << "Name"
         << right
         << setw(12) << "Price"
         << setw(8) << "Qty"
         << setw(15) << "Total Value"
         << endl;

    cout << "-------------------------------------------------------------"
         << endl;


    for (int i = 0; i < 5; i++)
    {
        products[i].displayDetails();
    }



    int highestIndex = 0;

    for (int i = 1; i < 5; i++)
    {
        if (products[i].totalValue() >
            products[highestIndex].totalValue())
        {
            highestIndex = i;
        }
    }


    cout << "\nHighest Value Product : "
         << products[highestIndex].getName()
         << " (Rs. "
         << fixed << setprecision(2)
         << products[highestIndex].totalValue()
         << ")" << endl;


    int threshold;

    cout << "\nEnter Low Stock Threshold: ";
    cin >> threshold;


    cout << "\nLow Stock (threshold: "
         << threshold
         << ") : ";


    bool foundLowStock = false;


    for (int i = 0; i < 5; i++)
    {
        if (products[i].isLowStock(threshold))
        {
            if (foundLowStock)
            {
                cout << ", ";
            }

            cout << products[i].getName();

            foundLowStock = true;
        }
    }


    if (!foundLowStock)
    {
        cout << "None";
    }

    cout << endl;



    cout << "\n\n========================================" << endl;
    cout << "           REORDER COST" << endl;
    cout << "========================================" << endl;


    int qty1 = 100;
    double unitPrice1 = 25.50;

    cout << "Integer Quantity Cost : Rs. "
         << reorderCost(qty1, unitPrice1)
         << endl;

    double qty2 = 12.5;
    double unitPrice2 = 80.00;

    cout << "Fractional Quantity Cost : Rs. "
         << reorderCost(qty2, unitPrice2)
         << endl;

    int qty3 = 50;
    double unitPrice3 = 100.00;
    double taxRate = 18.0;

    cout << "Cost With Tax : Rs. "
         << reorderCost(qty3, unitPrice3, taxRate)
         << endl;


    cout << "\n========================================" << endl;
    cout << "             DISCOUNT" << endl;
    cout << "========================================" << endl;


    cout << "Price after default 10% discount : Rs. "
         << applyDiscount(1000.00)
         << endl;


    cout << "Price after 20% discount : Rs. "
         << applyDiscount(1000.00, 20.0)
         << endl;


    return 0;
}