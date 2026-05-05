#include <iostream>
#include <vector>
#include <string>
#include <iomanip>

using namespace std;

// create a product class : store basic detail of the product

class product{
    public:
    string name;
    double price;
    int quantity;
    double total_price;

    product(string n, double p, int q, double tp){
        name =n;
        price = p;
        quantity = q;
        total_price = tp;

    }
};

// creat a shopping cart class : where store the product and calculate the total price of the cart
class cart{
    private:
    vector<product>item; // using vector for dynamic sizing

    public:
    // add product to the cart
    void add_product(string name, double price){
        for(auto &p : item){
            if(p.name == name){
                p.quantity++; // if product already exist in the cart, increase the quantity
                p.total_price += price; // update the total price of the product
                return;
            }
        }
        // If product not found, add it to the cart
        item.push_back(product(name, price, 1, price));
    }

    // Remove product by name
    void remove_product(string name){
        for (int i=0; i<item.size(); i++){
            if(item[i].name ==name){
                item.erase(item.begin()+i); // remove the product from the cart
                cout<<name<<"removed from the cart."<<endl;
                return ;
            }
        }
        cout<<name<<" not found in the cart."<<endl;
    }

    // Calculate total price and apply discount if applicable
    double totalCalculate(){
        double total = 0.0;
        for(const auto &p : item){
            total += (p.price * p.quantity); // calculate total price of the cart
        }

        // apply disount if total price is greater than 1200
        if(total >=1200){
            cout<<"Congratulations! You have received a 10% discount on your purchase."<<endl;
            total *= 0.9; // apply 10% discount
        }

        return total;
    }

    // Display Bill Summary
    void display_bill(){
        cout<< "<<<<<<<<< Bill Summary >>>>>>>>>"<<endl;
        cout<<left<<setw(15)<<"product"<<setw(10)<<"price"<<setw(10)<<"quantity"<<setw(13)<<"total price"<<endl;
        
        for(const auto &p: item){
            cout<<left<<setw(15)<<p.name<<setw(10)<<p.price<<setw(10)<<p.quantity<<setw(13)<<p.total_price<<endl;
        }
        cout<<"<<<<<<<<<<<<<<<<<<<>>>>>>>>>>>>>>>>>"<<endl;
        cout<<"Total Amount: "<<totalCalculate()<<endl;
    }
};

int main(){
    cart MYCART;

    //Adding products to the cart
    MYCART.add_product("Laptop", 40000);
    MYCART.add_product("AC", 13000);
    MYCART.add_product("Milk", 52);
    MYCART.add_product("Earphones", 1500);
    MYCART.display_bill();

    // Removing a product from the cart
    MYCART.remove_product("Earphones");
    // MYCART.display_bill();
    return 0;
}