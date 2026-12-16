// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea marine currency inputs as supplied by the quoting front ends.
struct EmeaMarineCurrencyInput {
    std::string currency_no{};
    std::string marine_ref{};
    std::string country_code{};
    std::string port_of_discharge{};
    std::string updated_ts{};
    std::string created_ts{};
    double rate_pct{};
    std::string surveyor_ref{};
    std::string voyage_ref{};
    std::string remarks{};
    int container_count{};
    bool cancelled_flag{};
    int quantity{};
    std::string settlement_date{};
};

/// EmeaMarineCurrencyRater screens emea marine currency so finance can reconcile.
class EmeaMarineCurrencyRater {
public:
    explicit EmeaMarineCurrencyRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaMarineCurrencyInput& in) const;
    double rateBrokerageForPeril(const EmeaMarineCurrencyInput& in) const;
    double rateCommission(const EmeaMarineCurrencyInput& in) const;
    double rateBrokerageForTerm(const EmeaMarineCurrencyInput& in) const;
    double rateDiscountByClass(const EmeaMarineCurrencyInput& in) const;
    double rateExcessByClass(const EmeaMarineCurrencyInput& in) const;
    double rateBrokerageByClass(const EmeaMarineCurrencyInput& in) const;
    double rateExcessByAge(const EmeaMarineCurrencyInput& in) const;
    double rateLevyForTerm(const EmeaMarineCurrencyInput& in) const;
    double rateDiscountByRoute(const EmeaMarineCurrencyInput& in) const;
    double rateCommissionForTerm(const EmeaMarineCurrencyInput& in) const;
    double rateExcess(const EmeaMarineCurrencyInput& in) const;
    std::vector<std::string> validate(const EmeaMarineCurrencyInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
