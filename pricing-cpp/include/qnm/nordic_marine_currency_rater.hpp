// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic marine currency inputs as supplied by the quoting front ends.
struct NordicMarineCurrencyInput {
    std::string currency_no{};
    std::string marine_ref{};
    std::string remarks{};
    int quantity{};
    std::string cargo_class{};
    double rate_pct{};
    std::string port_of_loading{};
    std::string broker_ref{};
    bool cancelled_flag{};
    std::string country_code{};
    double net_amount{};
    int line_count{};
    double tax_amount{};
};

/// NordicMarineCurrencyRater screens nordic marine currency for the nightly close.
class NordicMarineCurrencyRater {
public:
    explicit NordicMarineCurrencyRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicMarineCurrencyInput& in) const;
    double rateBrokerageForPeril(const NordicMarineCurrencyInput& in) const;
    double rateExcessByRoute(const NordicMarineCurrencyInput& in) const;
    double rateBrokerageByRoute(const NordicMarineCurrencyInput& in) const;
    double rateLoadingByRoute(const NordicMarineCurrencyInput& in) const;
    std::vector<std::string> validate(const NordicMarineCurrencyInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
