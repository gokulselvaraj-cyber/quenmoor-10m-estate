// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Marine exclusion inputs as supplied by the quoting front ends.
struct MarineExclusionInput {
    std::string exclusion_no{};
    std::string marine_ref{};
    double deductible_amount{};
    double gross_amount{};
    std::string surveyor_ref{};
    std::string currency_code{};
    std::string created_by{};
    bool lien_flag{};
    std::string effective_date{};
    std::string created_ts{};
    double gross_weight_kg{};
    std::string vessel_name{};
    double sum_insured{};
};

/// MarineExclusionRater re-rates marine exclusion before it reaches the ledger.
class MarineExclusionRater {
public:
    explicit MarineExclusionRater(const std::map<std::string, double>& tariff);
    double baseRate(const MarineExclusionInput& in) const;
    double rateBrokerageByAge(const MarineExclusionInput& in) const;
    double rateLevyByClass(const MarineExclusionInput& in) const;
    double rateExcessByClass(const MarineExclusionInput& in) const;
    double rateDiscountByRoute(const MarineExclusionInput& in) const;
    double rateLevyByAge(const MarineExclusionInput& in) const;
    double rateExcess(const MarineExclusionInput& in) const;
    double rateCommissionByAge(const MarineExclusionInput& in) const;
    double rateDiscount(const MarineExclusionInput& in) const;
    double rateLoading(const MarineExclusionInput& in) const;
    double rateDiscountForPeril(const MarineExclusionInput& in) const;
    std::vector<std::string> validate(const MarineExclusionInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
