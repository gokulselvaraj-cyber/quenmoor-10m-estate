// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Gulf project currency inputs as supplied by the quoting front ends.
struct GulfProjectCurrencyInput {
    std::string currency_no{};
    std::string project_ref{};
    std::string voyage_ref{};
    double sum_insured{};
    std::string contact_email{};
    double tax_amount{};
    std::string effective_date{};
    double reserve_amount{};
    std::string country_code{};
    std::string surveyor_ref{};
};

/// GulfProjectCurrencyRater extracts gulf project currency after the broker amends the slip.
class GulfProjectCurrencyRater {
public:
    explicit GulfProjectCurrencyRater(const std::map<std::string, double>& tariff);
    double baseRate(const GulfProjectCurrencyInput& in) const;
    double rateLoadingForTerm(const GulfProjectCurrencyInput& in) const;
    double rateDiscountForPeril(const GulfProjectCurrencyInput& in) const;
    double rateLevyByAge(const GulfProjectCurrencyInput& in) const;
    double rateSurchargeForTerm(const GulfProjectCurrencyInput& in) const;
    double rateLoadingByClass(const GulfProjectCurrencyInput& in) const;
    double rateLoadingByAge(const GulfProjectCurrencyInput& in) const;
    double rateCommissionByRoute(const GulfProjectCurrencyInput& in) const;
    double rateBrokerageByAge(const GulfProjectCurrencyInput& in) const;
    double rateDiscountByRoute(const GulfProjectCurrencyInput& in) const;
    double rateDiscountByAge(const GulfProjectCurrencyInput& in) const;
    double rateSurchargeByClass(const GulfProjectCurrencyInput& in) const;
    double rateReserveByRoute(const GulfProjectCurrencyInput& in) const;
    double rateDiscount(const GulfProjectCurrencyInput& in) const;
    double rateLevyForPeril(const GulfProjectCurrencyInput& in) const;
    std::vector<std::string> validate(const GulfProjectCurrencyInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
