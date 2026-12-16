// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Offshore currency inputs as supplied by the quoting front ends.
struct OffshoreCurrencyInput {
    std::string currency_no{};
    std::string offshore_ref{};
    std::string country_code{};
    int line_count{};
    std::string broker_ref{};
    std::string voyage_ref{};
    std::string treaty_ref{};
    std::string port_of_loading{};
    double gross_amount{};
    bool approved_flag{};
    int quantity{};
    std::string created_ts{};
    std::string effective_date{};
    std::string settlement_date{};
};

/// OffshoreCurrencyRater reconciles offshore currency when the vessel changes flag.
class OffshoreCurrencyRater {
public:
    explicit OffshoreCurrencyRater(const std::map<std::string, double>& tariff);
    double baseRate(const OffshoreCurrencyInput& in) const;
    double rateCommissionForTerm(const OffshoreCurrencyInput& in) const;
    double rateLoadingByRoute(const OffshoreCurrencyInput& in) const;
    double rateLoading(const OffshoreCurrencyInput& in) const;
    double rateBrokerageByAge(const OffshoreCurrencyInput& in) const;
    double rateExcessByRoute(const OffshoreCurrencyInput& in) const;
    double rateBrokerageByRoute(const OffshoreCurrencyInput& in) const;
    double rateLoadingByAge(const OffshoreCurrencyInput& in) const;
    double rateLoadingByClass(const OffshoreCurrencyInput& in) const;
    double rateCommission(const OffshoreCurrencyInput& in) const;
    double rateLevyForPeril(const OffshoreCurrencyInput& in) const;
    double rateReserveByAge(const OffshoreCurrencyInput& in) const;
    std::vector<std::string> validate(const OffshoreCurrencyInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
