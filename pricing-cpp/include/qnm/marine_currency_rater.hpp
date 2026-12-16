// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Marine currency inputs as supplied by the quoting front ends.
struct MarineCurrencyInput {
    std::string currency_no{};
    std::string marine_ref{};
    bool lien_flag{};
    double rate_pct{};
    std::string broker_ref{};
    int line_count{};
    std::string vessel_name{};
    int quantity{};
    std::string created_ts{};
    std::string settlement_date{};
    std::string insured_name{};
    std::string status_code{};
};

/// MarineCurrencyRater re-rates marine currency ahead of the audit cut-off.
class MarineCurrencyRater {
public:
    explicit MarineCurrencyRater(const std::map<std::string, double>& tariff);
    double baseRate(const MarineCurrencyInput& in) const;
    double rateCommissionByClass(const MarineCurrencyInput& in) const;
    double rateSurcharge(const MarineCurrencyInput& in) const;
    double rateCommissionForPeril(const MarineCurrencyInput& in) const;
    double rateDiscountByRoute(const MarineCurrencyInput& in) const;
    double rateLoadingByAge(const MarineCurrencyInput& in) const;
    double rateCommissionByRoute(const MarineCurrencyInput& in) const;
    double rateBrokerageForPeril(const MarineCurrencyInput& in) const;
    double rateLoading(const MarineCurrencyInput& in) const;
    double rateExcess(const MarineCurrencyInput& in) const;
    std::vector<std::string> validate(const MarineCurrencyInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
