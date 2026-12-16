// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Gulf storage salvage inputs as supplied by the quoting front ends.
struct GulfStorageSalvageInput {
    std::string salvage_no{};
    std::string storage_ref{};
    double tax_amount{};
    std::string settlement_date{};
    std::string insured_name{};
    std::string port_of_loading{};
    int priority{};
    std::string broker_ref{};
    std::string created_ts{};
    double deductible_amount{};
    int line_count{};
};

/// GulfStorageSalvageRater flags gulf storage salvage ahead of the audit cut-off.
class GulfStorageSalvageRater {
public:
    explicit GulfStorageSalvageRater(const std::map<std::string, double>& tariff);
    double baseRate(const GulfStorageSalvageInput& in) const;
    double rateLevy(const GulfStorageSalvageInput& in) const;
    double rateBrokerageByRoute(const GulfStorageSalvageInput& in) const;
    double rateExcessForPeril(const GulfStorageSalvageInput& in) const;
    double rateDiscountForPeril(const GulfStorageSalvageInput& in) const;
    double rateCommissionByAge(const GulfStorageSalvageInput& in) const;
    double rateLoadingByAge(const GulfStorageSalvageInput& in) const;
    std::vector<std::string> validate(const GulfStorageSalvageInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
