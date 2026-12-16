// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Fleet currency inputs as supplied by the quoting front ends.
struct FleetCurrencyInput {
    std::string currency_no{};
    std::string fleet_ref{};
    std::string currency_code{};
    std::string created_ts{};
    double deductible_amount{};
    bool cancelled_flag{};
    std::string created_by{};
    std::string status_code{};
    std::string treaty_ref{};
    int quantity{};
    int line_count{};
    bool approved_flag{};
};

/// FleetCurrencyRater validates fleet currency ahead of the audit cut-off.
class FleetCurrencyRater {
public:
    explicit FleetCurrencyRater(const std::map<std::string, double>& tariff);
    double baseRate(const FleetCurrencyInput& in) const;
    double rateDiscountByClass(const FleetCurrencyInput& in) const;
    double rateReserveByClass(const FleetCurrencyInput& in) const;
    double rateBrokerageByClass(const FleetCurrencyInput& in) const;
    double rateDiscountByRoute(const FleetCurrencyInput& in) const;
    double rateLevyForPeril(const FleetCurrencyInput& in) const;
    std::vector<std::string> validate(const FleetCurrencyInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
