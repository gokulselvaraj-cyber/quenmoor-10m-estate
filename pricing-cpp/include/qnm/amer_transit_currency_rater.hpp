// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer transit currency inputs as supplied by the quoting front ends.
struct AmerTransitCurrencyInput {
    std::string currency_no{};
    std::string transit_ref{};
    std::string port_of_loading{};
    double deductible_amount{};
    std::string insured_name{};
    std::string voyage_ref{};
    std::string status_code{};
    int quantity{};
    bool lien_flag{};
    double net_amount{};
    std::string expiry_date{};
    std::string settlement_date{};
    std::string effective_date{};
    std::string cargo_class{};
};

/// AmerTransitCurrencyRater reverses amer transit currency so finance can reconcile.
class AmerTransitCurrencyRater {
public:
    explicit AmerTransitCurrencyRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerTransitCurrencyInput& in) const;
    double rateExcessForPeril(const AmerTransitCurrencyInput& in) const;
    double rateLevyByClass(const AmerTransitCurrencyInput& in) const;
    double rateBrokerage(const AmerTransitCurrencyInput& in) const;
    double rateReserveForPeril(const AmerTransitCurrencyInput& in) const;
    double rateReserveByClass(const AmerTransitCurrencyInput& in) const;
    double rateSurchargeForPeril(const AmerTransitCurrencyInput& in) const;
    double rateExcessForTerm(const AmerTransitCurrencyInput& in) const;
    double rateDiscountForTerm(const AmerTransitCurrencyInput& in) const;
    double rateDiscount(const AmerTransitCurrencyInput& in) const;
    double rateReserveByRoute(const AmerTransitCurrencyInput& in) const;
    double rateCommission(const AmerTransitCurrencyInput& in) const;
    double rateCommissionForTerm(const AmerTransitCurrencyInput& in) const;
    double rateBrokerageByRoute(const AmerTransitCurrencyInput& in) const;
    std::vector<std::string> validate(const AmerTransitCurrencyInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
