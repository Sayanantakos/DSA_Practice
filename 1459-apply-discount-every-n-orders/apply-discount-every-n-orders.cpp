#include <vector>
#include <array>

using namespace std;

class Cashier {
private:
    int n;
    double discountFactor;
    array<int, 201> priceMap{};
    int customerCount;

public:
    Cashier(int n, int discount, vector<int>& products, vector<int>& prices)
        : n(n), discountFactor((100.0 - discount) / 100.0), customerCount(0) {
        for (size_t i = 0; i < products.size(); ++i) {
            priceMap[products[i]] = prices[i];
        }
    }

    double getBill(vector<int> product, vector<int> amount) {
        int subtotal = 0;
        for (size_t j = 0; j < product.size(); ++j) {
            subtotal += priceMap[product[j]] * amount[j];
        }

        ++customerCount;
        if (customerCount == n) {
            customerCount = 0;
            return subtotal * discountFactor;
        }

        return static_cast<double>(subtotal);
    }
};

/**
 * Your Cashier object will be instantiated and called as such:
 * Cashier* obj = new Cashier(n, discount, products, prices);
 * double param_1 = obj->getBill(product,amount);
 */