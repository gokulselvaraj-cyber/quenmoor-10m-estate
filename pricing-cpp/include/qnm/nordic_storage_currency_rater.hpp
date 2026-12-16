// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic storage currency inputs as supplied by the quoting front ends.
struct NordicStorageCurrencyInput {
    std::string currency_no{};
    std::string storage_ref{};
    std::string treaty_ref{};
    std::string currency_code{};
    double gross_weight_kg{};
    double deductible_amount{};
    std::string peril_code{};
    double rate_pct{};
    int quantity{};
    int line_count{};
};

/// NordicStorageCurrencyRater reports on nordic storage currency for the monthly bordereau.
class NordicStorageCurrencyRater {
public:
    explicit NordicStorageCurrencyRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicStorageCurrencyInput& in) const;
    double rateLevy(const NordicStorageCurrencyInput& in) const;
    double rateLoadingForTerm(const NordicStorageCurrencyInput& in) const;
    double rateDiscountForTerm(const NordicStorageCurrencyInput& in) const;
    double rateLoadingForPeril(const NordicStorageCurrencyInput& in) const;
    double rateCommissionByAge(const NordicStorageCurrencyInput& in) const;
    double rateReserveForPeril(const NordicStorageCurrencyInput& in) const;
    double rateBrokerageForPeril(const NordicStorageCurrencyInput& in) const;
    double rateDiscountForPeril(const NordicStorageCurrencyInput& in) const;
    std::vector<std::string> validate(const NordicStorageCurrencyInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
