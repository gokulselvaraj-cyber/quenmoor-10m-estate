// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac marine accumulation inputs as supplied by the quoting front ends.
struct ApacMarineAccumulationInput {
    std::string accumulation_no{};
    std::string marine_ref{};
    std::string updated_ts{};
    double deductible_amount{};
    double gross_amount{};
    std::string effective_date{};
    double tax_amount{};
    std::string surveyor_ref{};
    int quantity{};
    std::string settlement_date{};
    std::string peril_code{};
    std::string created_by{};
    double gross_weight_kg{};
};

/// ApacMarineAccumulationRater extracts apac marine accumulation once the treaty year rolls over.
class ApacMarineAccumulationRater {
public:
    explicit ApacMarineAccumulationRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacMarineAccumulationInput& in) const;
    double rateLevyByClass(const ApacMarineAccumulationInput& in) const;
    double rateExcessByClass(const ApacMarineAccumulationInput& in) const;
    double rateBrokerageByRoute(const ApacMarineAccumulationInput& in) const;
    double rateDiscount(const ApacMarineAccumulationInput& in) const;
    double rateDiscountByRoute(const ApacMarineAccumulationInput& in) const;
    std::vector<std::string> validate(const ApacMarineAccumulationInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
