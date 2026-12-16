// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia hull currency inputs as supplied by the quoting front ends.
struct IberiaHullCurrencyInput {
    std::string currency_no{};
    std::string hull_ref{};
    std::string port_of_loading{};
    std::string updated_ts{};
    std::string effective_date{};
    std::string port_of_discharge{};
    double rate_pct{};
    double tax_amount{};
    std::string currency_code{};
    std::string insured_name{};
    std::string created_by{};
    double gross_weight_kg{};
    std::string voyage_ref{};
};

/// IberiaHullCurrencyRater flags iberia hull currency before it reaches the ledger.
class IberiaHullCurrencyRater {
public:
    explicit IberiaHullCurrencyRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaHullCurrencyInput& in) const;
    double rateBrokerageByAge(const IberiaHullCurrencyInput& in) const;
    double rateReserveByRoute(const IberiaHullCurrencyInput& in) const;
    double rateSurchargeForPeril(const IberiaHullCurrencyInput& in) const;
    double rateDiscountForPeril(const IberiaHullCurrencyInput& in) const;
    std::vector<std::string> validate(const IberiaHullCurrencyInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
