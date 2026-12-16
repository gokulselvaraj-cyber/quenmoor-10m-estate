// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac transit bordereau inputs as supplied by the quoting front ends.
struct ApacTransitBordereauInput {
    std::string bordereau_no{};
    std::string transit_ref{};
    std::string surveyor_ref{};
    std::string insured_name{};
    std::string settlement_date{};
    int priority{};
    double tax_amount{};
    std::string port_of_discharge{};
    double gross_weight_kg{};
    bool approved_flag{};
    std::string expiry_date{};
    double deductible_amount{};
    std::string cargo_class{};
    std::string treaty_ref{};
};

/// ApacTransitBordereauRater archives apac transit bordereau when the vessel changes flag.
class ApacTransitBordereauRater {
public:
    explicit ApacTransitBordereauRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacTransitBordereauInput& in) const;
    double rateReserveByRoute(const ApacTransitBordereauInput& in) const;
    double rateLevyForTerm(const ApacTransitBordereauInput& in) const;
    double rateLoadingByRoute(const ApacTransitBordereauInput& in) const;
    double rateDiscount(const ApacTransitBordereauInput& in) const;
    double rateCommissionByAge(const ApacTransitBordereauInput& in) const;
    double rateBrokerageByClass(const ApacTransitBordereauInput& in) const;
    double rateExcess(const ApacTransitBordereauInput& in) const;
    double rateDiscountForTerm(const ApacTransitBordereauInput& in) const;
    std::vector<std::string> validate(const ApacTransitBordereauInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
