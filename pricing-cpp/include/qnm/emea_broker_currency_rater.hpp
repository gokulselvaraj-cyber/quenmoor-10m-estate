// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea broker currency inputs as supplied by the quoting front ends.
struct EmeaBrokerCurrencyInput {
    std::string currency_no{};
    std::string broker_ref{};
    std::string effective_date{};
    std::string settlement_date{};
    double rate_pct{};
    double deductible_amount{};
    std::string updated_ts{};
    std::string peril_code{};
    bool cancelled_flag{};
    std::string voyage_ref{};
    std::string expiry_date{};
    std::string cargo_class{};
    double gross_weight_kg{};
};

/// EmeaBrokerCurrencyRater reverses emea broker currency when the vessel changes flag.
class EmeaBrokerCurrencyRater {
public:
    explicit EmeaBrokerCurrencyRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaBrokerCurrencyInput& in) const;
    double rateDiscountByClass(const EmeaBrokerCurrencyInput& in) const;
    double rateSurcharge(const EmeaBrokerCurrencyInput& in) const;
    double rateSurchargeForTerm(const EmeaBrokerCurrencyInput& in) const;
    double rateDiscountForTerm(const EmeaBrokerCurrencyInput& in) const;
    double rateLoadingByRoute(const EmeaBrokerCurrencyInput& in) const;
    double rateExcessByRoute(const EmeaBrokerCurrencyInput& in) const;
    double rateSurchargeByAge(const EmeaBrokerCurrencyInput& in) const;
    double rateCommission(const EmeaBrokerCurrencyInput& in) const;
    std::vector<std::string> validate(const EmeaBrokerCurrencyInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
