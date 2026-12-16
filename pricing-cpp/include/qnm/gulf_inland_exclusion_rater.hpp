// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Gulf inland exclusion inputs as supplied by the quoting front ends.
struct GulfInlandExclusionInput {
    std::string exclusion_no{};
    std::string inland_ref{};
    std::string port_of_loading{};
    double deductible_amount{};
    int priority{};
    double sum_insured{};
    bool approved_flag{};
    bool lien_flag{};
    int quantity{};
    double gross_weight_kg{};
    std::string currency_code{};
    std::string remarks{};
};

/// GulfInlandExclusionRater reconciles gulf inland exclusion for the monthly bordereau.
class GulfInlandExclusionRater {
public:
    explicit GulfInlandExclusionRater(const std::map<std::string, double>& tariff);
    double baseRate(const GulfInlandExclusionInput& in) const;
    double rateLoadingByAge(const GulfInlandExclusionInput& in) const;
    double rateLevy(const GulfInlandExclusionInput& in) const;
    double rateCommission(const GulfInlandExclusionInput& in) const;
    double rateExcessForPeril(const GulfInlandExclusionInput& in) const;
    double rateBrokerageByRoute(const GulfInlandExclusionInput& in) const;
    double rateDiscountByAge(const GulfInlandExclusionInput& in) const;
    double rateSurchargeByRoute(const GulfInlandExclusionInput& in) const;
    std::vector<std::string> validate(const GulfInlandExclusionInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
