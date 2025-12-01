#include <iostream>
#include <vector>
#include <iomanip>
#include <limits>

struct Product {
    std::string name;
    std::string size;
    double price;
    int stock;
};

class SkincareShop {
private:
    std::vector<Product> products;
    std::vector<std::pair<Product, int>> cart;
    double total;

public:
    SkincareShop() : total(0) {
        products.push_back({"Cleanser", "80ML", 200.00, 15});
        products.push_back({"Serum", "40ML", 335.00, 10});
        products.push_back({"Moisturizer", "75ML", 300.00, 12});
        products.push_back({"Sunscreen", "50ML", 280.00, 20});
    }

    void showProducts() {
        std::cout << "\n=== AVAILABLE PRODUCTS ===\n";
        std::cout << std::left << std::setw(4) << "No." 
                  << std::setw(15) << "Product" 
                  << std::setw(10) << "Size" 
                  << std::setw(10) << "Price" 
                  << std::setw(8) << "Stock\n";
        std::cout << "-----------------------------------\n";
        
        for(int i = 0; i < products.size(); i++) {
            std::cout << std::left << std::setw(4) << i+1
                      << std::setw(15) << products[i].name
                      << std::setw(10) << products[i].size
                      << "₱" << std::setw(9) << std::fixed << std::setprecision(2) << products[i].price
                      << std::setw(8) << products[i].stock << "\n";
        }
    }

    void addToCart() {
        showProducts();
        
        std::cout << "\nEnter product number: ";
        int choice;
        std::cin >> choice;
        
        if(choice < 1 || choice > products.size()) {
            std::cout << "Invalid choice!\n";
            return;
        }
        
        Product& selected = products[choice-1];
        std::cout << "Enter quantity: ";
        int qty;
        std::cin >> qty;
        
        if(qty <= 0 || qty > selected.stock) {
            std::cout << "Invalid quantity!\n";
            return;
        }
        
        selected.stock -= qty;
        cart.push_back({selected, qty});
        total += selected.price * qty;
        
        std::cout << qty << " x " << selected.name << " added to cart.\n";
    }

    void showCart() {
        if(cart.empty()) {
            std::cout << "\nYour cart is empty.\n";
            return;
        }
        
        std::cout << "\n=== SHOPPING CART ===\n";
        std::cout << std::left << std::setw(15) << "Product" 
                  << std::setw(8) << "Qty" 
                  << std::setw(12) << "Price" 
                  << std::setw(12) << "Subtotal\n";
        std::cout << "----------------------------\n";
        
        for(auto& item : cart) {
            double subtotal = item.first.price * item.second;
            std::cout << std::left << std::setw(15) << item.first.name
                      << std::setw(8) << item.second
                      << "₱" << std::setw(11) << std::fixed << std::setprecision(2) << item.first.price
                      << "₱" << std::setw(11) << subtotal << "\n";
        }
        
        std::cout << "----------------------------\n";
        std::cout << "Total: ₱" << std::fixed << std::setprecision(2) << total << "\n";
    }

    void checkout() {
        if(cart.empty()) {
            std::cout << "\nCart is empty!\n";
            return;
        }
        
        showCart();
        std::cout << "\nConfirm purchase? (Y/N): ";
        char confirm;
        std::cin >> confirm;
        
        if(confirm == 'Y' || confirm == 'y') {
            std::cout << "\nPurchase complete! Thank you!\n";
            cart.clear();
            total = 0;
        } else {
            std::cout << "Purchase cancelled.\n";
        }
    }

    void run() {
        while(true) {
            std::cout << "\n=== SKINCARE SHOP ===\n";
            std::cout << "1. View Products\n";
            std::cout << "2. Add to Cart\n";
            std::cout << "3. View Cart\n";
            std::cout << "4. Checkout\n";
            std::cout << "5. Exit\n";
            std::cout << "Choice: ";
            
            int choice;
            std::cin >> choice;
            
            switch(choice) {
                case 1: showProducts(); break;
                case 2: addToCart(); break;
                case 3: showCart(); break;
                case 4: checkout(); break;
                case 5: 
                    std::cout << "Thank you for shopping!\n";
                    return;
                default:
                    std::cout << "Invalid choice!\n";
            }
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        }
    }
};

int main() {
    SkincareShop shop;
    shop.run();
    return 0;
}