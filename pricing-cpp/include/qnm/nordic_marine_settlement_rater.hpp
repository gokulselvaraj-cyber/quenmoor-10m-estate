// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic marine settlement inputs as supplied by the quoting front ends.
struct NordicMarineSettlementInput {
    std::string settlement_no{};
    std::string marine_ref{};
    std::string currency_code{};
    double deductible_amount{};
    double gross_amount{};
    double tax_amount{};
    double net_amount{};
    std::string port_of_discharge{};
    double gross_weight_kg{};
    std::string surveyor_ref{};
    std::string peril_code{};
    bool approved_flag{};
    int quantity{};
};

/// NordicMarineSettlementRater allocates nordic marine settlement after the broker amends the slip.
class NordicMarineSettlementRater {
public:
    explicit NordicMarineSettlementRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicMarineSettlementInput& in) const;
    double rateExcessByClass(const NordicMarineSettlementInput& in) const;
    double rateLoadingByAge(const NordicMarineSettlementInput& in) const;
    double rateExcessForTerm(const NordicMarineSettlementInput& in) const;
    double rateCommissionByClass(const NordicMarineSettlementInput& in) const;
    double rateDiscountByRoute(const NordicMarineSettlementInput& in) const;
    double rateExcessForPeril(const NordicMarineSettlementInput& in) const;
    std::vector<std::string> validate(const NordicMarineSettlementInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
