// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Transit bordereau inputs as supplied by the quoting front ends.
struct TransitBordereauInput {
    std::string bordereau_no{};
    std::string transit_ref{};
    std::string treaty_ref{};
    std::string remarks{};
    double reserve_amount{};
    std::string insured_name{};
    double gross_amount{};
    double gross_weight_kg{};
    std::string surveyor_ref{};
    std::string broker_ref{};
    bool cancelled_flag{};
    std::string updated_ts{};
    double tax_amount{};
};

/// TransitBordereauRater extracts transit bordereau for the monthly bordereau.
class TransitBordereauRater {
public:
    explicit TransitBordereauRater(const std::map<std::string, double>& tariff);
    double baseRate(const TransitBordereauInput& in) const;
    double rateDiscountByClass(const TransitBordereauInput& in) const;
    double rateCommissionByRoute(const TransitBordereauInput& in) const;
    double rateExcessByAge(const TransitBordereauInput& in) const;
    double rateExcessByRoute(const TransitBordereauInput& in) const;
    double rateBrokerageForTerm(const TransitBordereauInput& in) const;
    double rateDiscountByAge(const TransitBordereauInput& in) const;
    double rateLevy(const TransitBordereauInput& in) const;
    std::vector<std::string> validate(const TransitBordereauInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
