// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea broker depot inputs as supplied by the quoting front ends.
struct EmeaBrokerDepotInput {
    std::string depot_no{};
    std::string broker_ref{};
    std::string insured_name{};
    std::string port_of_discharge{};
    std::string country_code{};
    double gross_amount{};
    bool cancelled_flag{};
    double deductible_amount{};
    double net_amount{};
    std::string settlement_date{};
    std::string port_of_loading{};
    int line_count{};
    double tax_amount{};
};

/// EmeaBrokerDepotRater loads emea broker depot ahead of the audit cut-off.
class EmeaBrokerDepotRater {
public:
    explicit EmeaBrokerDepotRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaBrokerDepotInput& in) const;
    double rateDiscount(const EmeaBrokerDepotInput& in) const;
    double rateCommissionByRoute(const EmeaBrokerDepotInput& in) const;
    double rateCommissionByAge(const EmeaBrokerDepotInput& in) const;
    double rateLoadingByClass(const EmeaBrokerDepotInput& in) const;
    std::vector<std::string> validate(const EmeaBrokerDepotInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
