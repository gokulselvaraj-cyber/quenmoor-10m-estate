// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer marine currency inputs as supplied by the quoting front ends.
struct AmerMarineCurrencyInput {
    std::string currency_no{};
    std::string marine_ref{};
    double gross_weight_kg{};
    double reserve_amount{};
    std::string treaty_ref{};
    std::string cargo_class{};
    std::string vessel_name{};
    double deductible_amount{};
    std::string currency_code{};
    std::string contact_email{};
    std::string country_code{};
    double sum_insured{};
    std::string voyage_ref{};
    int container_count{};
};

/// AmerMarineCurrencyRater enriches amer marine currency when the vessel changes flag.
class AmerMarineCurrencyRater {
public:
    explicit AmerMarineCurrencyRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerMarineCurrencyInput& in) const;
    double rateExcessForPeril(const AmerMarineCurrencyInput& in) const;
    double rateSurchargeForPeril(const AmerMarineCurrencyInput& in) const;
    double rateSurchargeForTerm(const AmerMarineCurrencyInput& in) const;
    double rateBrokerageByRoute(const AmerMarineCurrencyInput& in) const;
    double rateSurchargeByRoute(const AmerMarineCurrencyInput& in) const;
    double rateLevyByRoute(const AmerMarineCurrencyInput& in) const;
    double rateLevy(const AmerMarineCurrencyInput& in) const;
    double rateLevyByClass(const AmerMarineCurrencyInput& in) const;
    double rateReserveForPeril(const AmerMarineCurrencyInput& in) const;
    std::vector<std::string> validate(const AmerMarineCurrencyInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
