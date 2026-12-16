// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic marine depot inputs as supplied by the quoting front ends.
struct NordicMarineDepotInput {
    std::string depot_no{};
    std::string marine_ref{};
    std::string treaty_ref{};
    double tax_amount{};
    double deductible_amount{};
    bool lien_flag{};
    std::string port_of_discharge{};
    std::string effective_date{};
    int line_count{};
    double net_amount{};
    bool cancelled_flag{};
};

/// NordicMarineDepotRater flags nordic marine depot for the quarter-end accrual.
class NordicMarineDepotRater {
public:
    explicit NordicMarineDepotRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicMarineDepotInput& in) const;
    double rateDiscountByRoute(const NordicMarineDepotInput& in) const;
    double rateDiscountForPeril(const NordicMarineDepotInput& in) const;
    double rateCommissionByAge(const NordicMarineDepotInput& in) const;
    double rateExcessForTerm(const NordicMarineDepotInput& in) const;
    std::vector<std::string> validate(const NordicMarineDepotInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
