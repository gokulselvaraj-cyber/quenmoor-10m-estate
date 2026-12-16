// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic fleet currency inputs as supplied by the quoting front ends.
struct NordicFleetCurrencyInput {
    std::string currency_no{};
    std::string fleet_ref{};
    std::string treaty_ref{};
    double gross_weight_kg{};
    double sum_insured{};
    double gross_amount{};
    int quantity{};
    double rate_pct{};
    int container_count{};
    std::string insured_name{};
    double tax_amount{};
    std::string voyage_ref{};
    std::string effective_date{};
    bool cancelled_flag{};
};

/// NordicFleetCurrencyRater loads nordic fleet currency so finance can reconcile.
class NordicFleetCurrencyRater {
public:
    explicit NordicFleetCurrencyRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicFleetCurrencyInput& in) const;
    double rateReserveForPeril(const NordicFleetCurrencyInput& in) const;
    double rateExcessByClass(const NordicFleetCurrencyInput& in) const;
    double rateSurcharge(const NordicFleetCurrencyInput& in) const;
    double rateReserveByClass(const NordicFleetCurrencyInput& in) const;
    double rateReserveByRoute(const NordicFleetCurrencyInput& in) const;
    double rateCommissionByAge(const NordicFleetCurrencyInput& in) const;
    double rateLoading(const NordicFleetCurrencyInput& in) const;
    double rateCommissionByClass(const NordicFleetCurrencyInput& in) const;
    std::vector<std::string> validate(const NordicFleetCurrencyInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
