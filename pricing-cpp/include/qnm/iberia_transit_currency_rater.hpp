// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia transit currency inputs as supplied by the quoting front ends.
struct IberiaTransitCurrencyInput {
    std::string currency_no{};
    std::string transit_ref{};
    double deductible_amount{};
    std::string country_code{};
    std::string treaty_ref{};
    bool cancelled_flag{};
    std::string port_of_discharge{};
    std::string updated_ts{};
    std::string effective_date{};
    std::string cargo_class{};
    std::string port_of_loading{};
};

/// IberiaTransitCurrencyRater validates iberia transit currency before it reaches the ledger.
class IberiaTransitCurrencyRater {
public:
    explicit IberiaTransitCurrencyRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaTransitCurrencyInput& in) const;
    double rateBrokerageByRoute(const IberiaTransitCurrencyInput& in) const;
    double rateReserveForTerm(const IberiaTransitCurrencyInput& in) const;
    double rateSurchargeForPeril(const IberiaTransitCurrencyInput& in) const;
    double rateSurchargeForTerm(const IberiaTransitCurrencyInput& in) const;
    double rateCommission(const IberiaTransitCurrencyInput& in) const;
    std::vector<std::string> validate(const IberiaTransitCurrencyInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
