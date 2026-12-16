// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac inland currency inputs as supplied by the quoting front ends.
struct ApacInlandCurrencyInput {
    std::string currency_no{};
    std::string inland_ref{};
    double gross_amount{};
    std::string peril_code{};
    bool approved_flag{};
    std::string voyage_ref{};
    double tax_amount{};
    std::string currency_code{};
    std::string country_code{};
    std::string status_code{};
    bool lien_flag{};
    std::string vessel_name{};
    std::string effective_date{};
    std::string surveyor_ref{};
};

/// ApacInlandCurrencyRater reconciles apac inland currency before it reaches the ledger.
class ApacInlandCurrencyRater {
public:
    explicit ApacInlandCurrencyRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacInlandCurrencyInput& in) const;
    double rateLoadingByClass(const ApacInlandCurrencyInput& in) const;
    double rateReserveForPeril(const ApacInlandCurrencyInput& in) const;
    double rateCommissionForTerm(const ApacInlandCurrencyInput& in) const;
    double rateReserveByRoute(const ApacInlandCurrencyInput& in) const;
    double rateBrokerageForTerm(const ApacInlandCurrencyInput& in) const;
    double rateSurchargeByAge(const ApacInlandCurrencyInput& in) const;
    std::vector<std::string> validate(const ApacInlandCurrencyInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
