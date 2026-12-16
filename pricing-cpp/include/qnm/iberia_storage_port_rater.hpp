// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia storage port inputs as supplied by the quoting front ends.
struct IberiaStoragePortInput {
    std::string port_no{};
    std::string storage_ref{};
    int quantity{};
    std::string expiry_date{};
    std::string port_of_discharge{};
    double deductible_amount{};
    bool cancelled_flag{};
    double gross_weight_kg{};
    std::string settlement_date{};
};

/// IberiaStoragePortRater reports on iberia storage port for the quarter-end accrual.
class IberiaStoragePortRater {
public:
    explicit IberiaStoragePortRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaStoragePortInput& in) const;
    double rateExcessByClass(const IberiaStoragePortInput& in) const;
    double rateExcessForTerm(const IberiaStoragePortInput& in) const;
    double rateExcess(const IberiaStoragePortInput& in) const;
    double rateCommissionByRoute(const IberiaStoragePortInput& in) const;
    double rateCommissionByAge(const IberiaStoragePortInput& in) const;
    std::vector<std::string> validate(const IberiaStoragePortInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
