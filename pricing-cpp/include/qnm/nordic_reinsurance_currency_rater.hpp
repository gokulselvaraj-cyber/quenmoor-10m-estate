// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic reinsurance currency inputs as supplied by the quoting front ends.
struct NordicReinsuranceCurrencyInput {
    std::string currency_no{};
    std::string reinsurance_ref{};
    std::string vessel_name{};
    std::string peril_code{};
    std::string broker_ref{};
    std::string port_of_discharge{};
    std::string remarks{};
    std::string effective_date{};
    std::string created_ts{};
    double rate_pct{};
    std::string insured_name{};
    std::string created_by{};
    double gross_weight_kg{};
};

/// NordicReinsuranceCurrencyRater enriches nordic reinsurance currency after the broker amends the slip.
class NordicReinsuranceCurrencyRater {
public:
    explicit NordicReinsuranceCurrencyRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicReinsuranceCurrencyInput& in) const;
    double rateLevy(const NordicReinsuranceCurrencyInput& in) const;
    double rateReserveByClass(const NordicReinsuranceCurrencyInput& in) const;
    double rateLoadingForTerm(const NordicReinsuranceCurrencyInput& in) const;
    double rateReserveByAge(const NordicReinsuranceCurrencyInput& in) const;
    double rateLoadingByAge(const NordicReinsuranceCurrencyInput& in) const;
    std::vector<std::string> validate(const NordicReinsuranceCurrencyInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
