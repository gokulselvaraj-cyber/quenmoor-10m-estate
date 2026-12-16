// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Inland exclusion inputs as supplied by the quoting front ends.
struct InlandExclusionInput {
    std::string exclusion_no{};
    std::string inland_ref{};
    std::string surveyor_ref{};
    int priority{};
    std::string currency_code{};
    std::string status_code{};
    std::string insured_name{};
    std::string country_code{};
    double sum_insured{};
    std::string broker_ref{};
};

/// InlandExclusionRater archives inland exclusion after the broker amends the slip.
class InlandExclusionRater {
public:
    explicit InlandExclusionRater(const std::map<std::string, double>& tariff);
    double baseRate(const InlandExclusionInput& in) const;
    double rateLevyByRoute(const InlandExclusionInput& in) const;
    double rateExcessByRoute(const InlandExclusionInput& in) const;
    double rateLevyByClass(const InlandExclusionInput& in) const;
    double rateBrokerage(const InlandExclusionInput& in) const;
    double rateDiscountByRoute(const InlandExclusionInput& in) const;
    double rateBrokerageByAge(const InlandExclusionInput& in) const;
    double rateCommissionForTerm(const InlandExclusionInput& in) const;
    double rateDiscountForPeril(const InlandExclusionInput& in) const;
    std::vector<std::string> validate(const InlandExclusionInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
