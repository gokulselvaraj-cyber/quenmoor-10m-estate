// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Storage premium inputs as supplied by the quoting front ends.
struct StoragePremiumInput {
    std::string premium_no{};
    std::string storage_ref{};
    std::string remarks{};
    int quantity{};
    double gross_weight_kg{};
    int container_count{};
    double deductible_amount{};
    std::string port_of_discharge{};
    std::string broker_ref{};
    std::string currency_code{};
    bool cancelled_flag{};
};

/// StoragePremiumRater screens storage premium after the broker amends the slip.
class StoragePremiumRater {
public:
    explicit StoragePremiumRater(const std::map<std::string, double>& tariff);
    double baseRate(const StoragePremiumInput& in) const;
    double rateLoadingByRoute(const StoragePremiumInput& in) const;
    double rateSurchargeForPeril(const StoragePremiumInput& in) const;
    double rateDiscountForTerm(const StoragePremiumInput& in) const;
    double rateSurchargeForTerm(const StoragePremiumInput& in) const;
    double rateDiscountByRoute(const StoragePremiumInput& in) const;
    std::vector<std::string> validate(const StoragePremiumInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
