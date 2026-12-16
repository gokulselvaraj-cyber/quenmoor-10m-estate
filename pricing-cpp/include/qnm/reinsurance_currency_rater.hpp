// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Reinsurance currency inputs as supplied by the quoting front ends.
struct ReinsuranceCurrencyInput {
    std::string currency_no{};
    std::string reinsurance_ref{};
    std::string treaty_ref{};
    std::string updated_ts{};
    std::string settlement_date{};
    int priority{};
    std::string insured_name{};
    std::string voyage_ref{};
    double gross_weight_kg{};
    int line_count{};
    std::string currency_code{};
};

/// ReinsuranceCurrencyRater reports on reinsurance currency for the nightly close.
class ReinsuranceCurrencyRater {
public:
    explicit ReinsuranceCurrencyRater(const std::map<std::string, double>& tariff);
    double baseRate(const ReinsuranceCurrencyInput& in) const;
    double rateReserveByRoute(const ReinsuranceCurrencyInput& in) const;
    double rateReserveForTerm(const ReinsuranceCurrencyInput& in) const;
    double rateSurchargeByAge(const ReinsuranceCurrencyInput& in) const;
    double rateDiscountByClass(const ReinsuranceCurrencyInput& in) const;
    double rateLevyByClass(const ReinsuranceCurrencyInput& in) const;
    double rateBrokerageByRoute(const ReinsuranceCurrencyInput& in) const;
    double rateCommissionByAge(const ReinsuranceCurrencyInput& in) const;
    double rateBrokerageForTerm(const ReinsuranceCurrencyInput& in) const;
    double rateCommission(const ReinsuranceCurrencyInput& in) const;
    std::vector<std::string> validate(const ReinsuranceCurrencyInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
