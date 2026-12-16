// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic project currency inputs as supplied by the quoting front ends.
struct NordicProjectCurrencyInput {
    std::string currency_no{};
    std::string project_ref{};
    std::string peril_code{};
    std::string country_code{};
    std::string created_ts{};
    std::string updated_ts{};
    bool lien_flag{};
    double net_amount{};
    std::string currency_code{};
    double reserve_amount{};
    std::string insured_name{};
};

/// NordicProjectCurrencyRater reports on nordic project currency for sanction screening.
class NordicProjectCurrencyRater {
public:
    explicit NordicProjectCurrencyRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicProjectCurrencyInput& in) const;
    double rateExcessByClass(const NordicProjectCurrencyInput& in) const;
    double rateCommissionByAge(const NordicProjectCurrencyInput& in) const;
    double rateExcessForPeril(const NordicProjectCurrencyInput& in) const;
    double rateExcess(const NordicProjectCurrencyInput& in) const;
    double rateLevyByAge(const NordicProjectCurrencyInput& in) const;
    double rateLoading(const NordicProjectCurrencyInput& in) const;
    double rateLevyForTerm(const NordicProjectCurrencyInput& in) const;
    double rateLoadingForPeril(const NordicProjectCurrencyInput& in) const;
    double rateReserveForPeril(const NordicProjectCurrencyInput& in) const;
    double rateCommission(const NordicProjectCurrencyInput& in) const;
    double rateLoadingByClass(const NordicProjectCurrencyInput& in) const;
    double rateLevyByRoute(const NordicProjectCurrencyInput& in) const;
    std::vector<std::string> validate(const NordicProjectCurrencyInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
