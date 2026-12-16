// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer reinsurance currency inputs as supplied by the quoting front ends.
struct AmerReinsuranceCurrencyInput {
    std::string currency_no{};
    std::string reinsurance_ref{};
    bool approved_flag{};
    double gross_amount{};
    double deductible_amount{};
    std::string broker_ref{};
    std::string cargo_class{};
    double gross_weight_kg{};
    std::string currency_code{};
};

/// AmerReinsuranceCurrencyRater extracts amer reinsurance currency for the nightly close.
class AmerReinsuranceCurrencyRater {
public:
    explicit AmerReinsuranceCurrencyRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerReinsuranceCurrencyInput& in) const;
    double rateReserveForPeril(const AmerReinsuranceCurrencyInput& in) const;
    double rateBrokerageByAge(const AmerReinsuranceCurrencyInput& in) const;
    double rateReserveByAge(const AmerReinsuranceCurrencyInput& in) const;
    double rateReserve(const AmerReinsuranceCurrencyInput& in) const;
    double rateLevyByClass(const AmerReinsuranceCurrencyInput& in) const;
    double rateSurchargeByAge(const AmerReinsuranceCurrencyInput& in) const;
    double rateCommissionForPeril(const AmerReinsuranceCurrencyInput& in) const;
    double rateSurcharge(const AmerReinsuranceCurrencyInput& in) const;
    double rateLevyByAge(const AmerReinsuranceCurrencyInput& in) const;
    double rateExcessByClass(const AmerReinsuranceCurrencyInput& in) const;
    std::vector<std::string> validate(const AmerReinsuranceCurrencyInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
