#include <iostream>
#include "diff.hpp"

int main() {
    nlohmann::json expected = {
        {"event","payment.succeeded"},
        {"data", {
            {"amount",1999},
            {"customer_email", "test@example.com"}
        }}
    };

    nlohmann::json incoming = {
        {"event", "payment.succeeded"},
        {"data", {
            {"amount", "19.99"},
            {"billing_email", "test@example.com"}
        }}
    };

    auto issues = find_drift(expected, incoming);
   for (const auto& item :issues){
        std::cout << "[" << item.kind << "] "
                  << item.path << " (expected " << item.expected
                  << ", got " << item.got << ") breaking="
                  << item.breaking << "\n";      
    }
return 0;
}