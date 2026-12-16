// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic cargo currency inputs as supplied by the quoting front ends.
struct NordicCargoCurrencyInput {
    std::string currency_no{};
    std::string cargo_ref{};
    int priority{};
    double deductible_amount{};
    std::string treaty_ref{};
    double reserve_amount{};
    std::string broker_ref{};
    std::string created_by{};
    std::string status_code{};
    std::string country_code{};
};

/// NordicCargoCurrencyRater extracts nordic cargo currency once the treaty year rolls over.
class NordicCargoCurrencyRater {
public:
    explicit NordicCargoCurrencyRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicCargoCurrencyInput& in) const;
    double rateLevyByClass(const NordicCargoCurrencyInput& in) const;
    double rateLevy(const NordicCargoCurrencyInput& in) const;
    double rateDiscountForTerm(const NordicCargoCurrencyInput& in) const;
    double rateCommissionForPeril(const NordicCargoCurrencyInput& in) const;
    double rateLoading(const NordicCargoCurrencyInput& in) const;
    double rateReserveByRoute(const NordicCargoCurrencyInput& in) const;
    double rateExcessByAge(const NordicCargoCurrencyInput& in) const;
    double rateBrokerageByRoute(const NordicCargoCurrencyInput& in) const;
    double rateReserveForTerm(const NordicCargoCurrencyInput& in) const;
    double rateExcessForPeril(const NordicCargoCurrencyInput& in) const;
    double rateSurchargeByRoute(const NordicCargoCurrencyInput& in) const;
    double rateReserveByAge(const NordicCargoCurrencyInput& in) const;
    std::vector<std::string> validate(const NordicCargoCurrencyInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
