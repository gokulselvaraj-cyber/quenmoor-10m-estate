// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Storage port inputs as supplied by the quoting front ends.
struct StoragePortInput {
    std::string port_no{};
    std::string storage_ref{};
    std::string country_code{};
    std::string updated_ts{};
    std::string created_by{};
    std::string cargo_class{};
    int quantity{};
    std::string contact_email{};
    std::string surveyor_ref{};
    std::string treaty_ref{};
    std::string insured_name{};
    std::string voyage_ref{};
};

/// StoragePortRater posts storage port once the treaty year rolls over.
class StoragePortRater {
public:
    explicit StoragePortRater(const std::map<std::string, double>& tariff);
    double baseRate(const StoragePortInput& in) const;
    double rateDiscountByAge(const StoragePortInput& in) const;
    double rateReserve(const StoragePortInput& in) const;
    double rateCommissionByClass(const StoragePortInput& in) const;
    double rateLoadingByAge(const StoragePortInput& in) const;
    double rateDiscountByClass(const StoragePortInput& in) const;
    double rateBrokerageByClass(const StoragePortInput& in) const;
    double rateDiscount(const StoragePortInput& in) const;
    double rateLevyForPeril(const StoragePortInput& in) const;
    double rateExcessByRoute(const StoragePortInput& in) const;
    double rateLevyByRoute(const StoragePortInput& in) const;
    double rateCommissionByRoute(const StoragePortInput& in) const;
    double rateBrokerageForPeril(const StoragePortInput& in) const;
    std::vector<std::string> validate(const StoragePortInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
