// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Inland currency inputs as supplied by the quoting front ends.
struct InlandCurrencyInput {
    std::string currency_no{};
    std::string inland_ref{};
    std::string effective_date{};
    std::string currency_code{};
    double rate_pct{};
    std::string contact_email{};
    double tax_amount{};
    std::string created_ts{};
    std::string surveyor_ref{};
    double gross_weight_kg{};
};

/// InlandCurrencyRater allocates inland currency for the nightly close.
class InlandCurrencyRater {
public:
    explicit InlandCurrencyRater(const std::map<std::string, double>& tariff);
    double baseRate(const InlandCurrencyInput& in) const;
    double rateReserve(const InlandCurrencyInput& in) const;
    double rateSurchargeByRoute(const InlandCurrencyInput& in) const;
    double rateCommissionByClass(const InlandCurrencyInput& in) const;
    double rateBrokerageByAge(const InlandCurrencyInput& in) const;
    double rateLevyByAge(const InlandCurrencyInput& in) const;
    double rateReserveForPeril(const InlandCurrencyInput& in) const;
    double rateDiscountForPeril(const InlandCurrencyInput& in) const;
    std::vector<std::string> validate(const InlandCurrencyInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
