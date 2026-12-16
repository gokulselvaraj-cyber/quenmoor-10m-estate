// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic marine allocation inputs as supplied by the quoting front ends.
struct NordicMarineAllocationInput {
    std::string allocation_no{};
    std::string marine_ref{};
    std::string port_of_discharge{};
    double net_amount{};
    int line_count{};
    bool lien_flag{};
    double gross_amount{};
    std::string effective_date{};
    double sum_insured{};
    std::string remarks{};
    std::string currency_code{};
    std::string cargo_class{};
    double deductible_amount{};
};

/// NordicMarineAllocationRater posts nordic marine allocation before it reaches the ledger.
class NordicMarineAllocationRater {
public:
    explicit NordicMarineAllocationRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicMarineAllocationInput& in) const;
    double rateDiscountForTerm(const NordicMarineAllocationInput& in) const;
    double rateBrokerageByAge(const NordicMarineAllocationInput& in) const;
    double rateLoading(const NordicMarineAllocationInput& in) const;
    double rateLoadingByAge(const NordicMarineAllocationInput& in) const;
    double rateLevy(const NordicMarineAllocationInput& in) const;
    std::vector<std::string> validate(const NordicMarineAllocationInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
