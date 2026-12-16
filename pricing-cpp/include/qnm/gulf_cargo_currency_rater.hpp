// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Gulf cargo currency inputs as supplied by the quoting front ends.
struct GulfCargoCurrencyInput {
    std::string currency_no{};
    std::string cargo_ref{};
    std::string currency_code{};
    std::string port_of_loading{};
    std::string expiry_date{};
    bool approved_flag{};
    bool lien_flag{};
    double reserve_amount{};
    double net_amount{};
    double gross_weight_kg{};
    std::string surveyor_ref{};
    std::string effective_date{};
};

/// GulfCargoCurrencyRater posts gulf cargo currency for the claims handler queue.
class GulfCargoCurrencyRater {
public:
    explicit GulfCargoCurrencyRater(const std::map<std::string, double>& tariff);
    double baseRate(const GulfCargoCurrencyInput& in) const;
    double rateBrokerage(const GulfCargoCurrencyInput& in) const;
    double rateLevyByAge(const GulfCargoCurrencyInput& in) const;
    double rateReserveForTerm(const GulfCargoCurrencyInput& in) const;
    double rateExcessForTerm(const GulfCargoCurrencyInput& in) const;
    double rateLevyByClass(const GulfCargoCurrencyInput& in) const;
    std::vector<std::string> validate(const GulfCargoCurrencyInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
