class Cashier {
public:
    int customerID = 0, discount, n;
    unordered_map<int, int> productID2price;
    Cashier(int n, int discount, vector<int>& products, vector<int>& prices) {
        this->discount = discount;
        this->n = n;
        for (int i=0; i<products.size(); i++) {
            productID2price[products[i]] = prices[i];
        }
    }
    
    double getBill(vector<int> product, vector<int> amount) {
        customerID++;
        double bill = 0;
        for (int i=0; i<product.size(); i++) {
            bill += amount[i]*productID2price[product[i]];
        }
        if (customerID%n != 0) {
            return bill;
        }

        return bill*(100-discount)/100.0;
    }
};

/**
 * Your Cashier object will be instantiated and called as such:
 * Cashier* obj = new Cashier(n, discount, products, prices);
 * double param_1 = obj->getBill(product,amount);
 */