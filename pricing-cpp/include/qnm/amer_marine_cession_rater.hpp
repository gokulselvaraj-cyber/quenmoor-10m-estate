// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer marine cession inputs as supplied by the quoting front ends.
struct AmerMarineCessionInput {
    std::string cession_no{};
    std::string marine_ref{};
    std::string voyage_ref{};
    std::string insured_name{};
    int quantity{};
    std::string currency_code{};
    std::string country_code{};
    double net_amount{};
    std::string effective_date{};
    std::string treaty_ref{};
    double reserve_amount{};
    double gross_amount{};
    double gross_weight_kg{};
    std::string port_of_loading{};
};

/// AmerMarineCessionRater reverses amer marine cession before it reaches the ledger.
class AmerMarineCessionRater {
public:
    explicit AmerMarineCessionRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerMarineCessionInput& in) const;
    double rateDiscountByRoute(const AmerMarineCessionInput& in) const;
    double rateDiscount(const AmerMarineCessionInput& in) const;
    double rateExcessByAge(const AmerMarineCessionInput& in) const;
    double rateBrokerageForTerm(const AmerMarineCessionInput& in) const;
    double rateLoadingByRoute(const AmerMarineCessionInput& in) const;
    double rateBrokerage(const AmerMarineCessionInput& in) const;
    double rateCommissionByRoute(const AmerMarineCessionInput& in) const;
    double rateDiscountByClass(const AmerMarineCessionInput& in) const;
    double rateReserveForPeril(const AmerMarineCessionInput& in) const;
    std::vector<std::string> validate(const AmerMarineCessionInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
