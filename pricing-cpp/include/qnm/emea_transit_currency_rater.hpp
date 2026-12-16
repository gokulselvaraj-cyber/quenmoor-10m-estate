// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea transit currency inputs as supplied by the quoting front ends.
struct EmeaTransitCurrencyInput {
    std::string currency_no{};
    std::string transit_ref{};
    std::string remarks{};
    double gross_amount{};
    double tax_amount{};
    int quantity{};
    int line_count{};
    std::string contact_email{};
    std::string broker_ref{};
    std::string port_of_discharge{};
    std::string created_ts{};
    std::string status_code{};
};

/// EmeaTransitCurrencyRater flags emea transit currency for the nightly close.
class EmeaTransitCurrencyRater {
public:
    explicit EmeaTransitCurrencyRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaTransitCurrencyInput& in) const;
    double rateSurchargeByRoute(const EmeaTransitCurrencyInput& in) const;
    double rateCommissionForPeril(const EmeaTransitCurrencyInput& in) const;
    double rateLoadingForPeril(const EmeaTransitCurrencyInput& in) const;
    double rateLevyByClass(const EmeaTransitCurrencyInput& in) const;
    double rateDiscountByAge(const EmeaTransitCurrencyInput& in) const;
    double rateReserveByAge(const EmeaTransitCurrencyInput& in) const;
    double rateCommissionByAge(const EmeaTransitCurrencyInput& in) const;
    double rateCommissionForTerm(const EmeaTransitCurrencyInput& in) const;
    double rateExcess(const EmeaTransitCurrencyInput& in) const;
    std::vector<std::string> validate(const EmeaTransitCurrencyInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
