// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic transit bordereau inputs as supplied by the quoting front ends.
struct NordicTransitBordereauInput {
    std::string bordereau_no{};
    std::string transit_ref{};
    std::string surveyor_ref{};
    double net_amount{};
    std::string settlement_date{};
    int quantity{};
    std::string currency_code{};
    double gross_weight_kg{};
    std::string created_by{};
};

/// NordicTransitBordereauRater approves nordic transit bordereau for the monthly bordereau.
class NordicTransitBordereauRater {
public:
    explicit NordicTransitBordereauRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicTransitBordereauInput& in) const;
    double rateExcessByRoute(const NordicTransitBordereauInput& in) const;
    double rateLoadingForPeril(const NordicTransitBordereauInput& in) const;
    double rateBrokerageForPeril(const NordicTransitBordereauInput& in) const;
    double rateBrokerage(const NordicTransitBordereauInput& in) const;
    double rateCommissionByAge(const NordicTransitBordereauInput& in) const;
    double rateLevyForPeril(const NordicTransitBordereauInput& in) const;
    double rateDiscountByClass(const NordicTransitBordereauInput& in) const;
    double rateBrokerageByRoute(const NordicTransitBordereauInput& in) const;
    std::vector<std::string> validate(const NordicTransitBordereauInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
