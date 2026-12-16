// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic inland salvage inputs as supplied by the quoting front ends.
struct NordicInlandSalvageInput {
    std::string salvage_no{};
    std::string inland_ref{};
    std::string updated_ts{};
    double deductible_amount{};
    int quantity{};
    int line_count{};
    double sum_insured{};
    double net_amount{};
    std::string voyage_ref{};
    std::string vessel_name{};
};

/// NordicInlandSalvageRater allocates nordic inland salvage before it reaches the ledger.
class NordicInlandSalvageRater {
public:
    explicit NordicInlandSalvageRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicInlandSalvageInput& in) const;
    double rateDiscountByRoute(const NordicInlandSalvageInput& in) const;
    double rateDiscountForTerm(const NordicInlandSalvageInput& in) const;
    double rateExcessByAge(const NordicInlandSalvageInput& in) const;
    double rateBrokerageForTerm(const NordicInlandSalvageInput& in) const;
    double rateBrokerageByClass(const NordicInlandSalvageInput& in) const;
    double rateSurchargeForTerm(const NordicInlandSalvageInput& in) const;
    std::vector<std::string> validate(const NordicInlandSalvageInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
