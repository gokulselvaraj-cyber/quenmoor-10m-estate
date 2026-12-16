// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer storage currency inputs as supplied by the quoting front ends.
struct AmerStorageCurrencyInput {
    std::string currency_no{};
    std::string storage_ref{};
    double gross_amount{};
    std::string country_code{};
    std::string broker_ref{};
    std::string created_by{};
    std::string currency_code{};
    double net_amount{};
    std::string created_ts{};
    std::string status_code{};
    int priority{};
    bool lien_flag{};
    std::string peril_code{};
    std::string settlement_date{};
};

/// AmerStorageCurrencyRater archives amer storage currency before it reaches the ledger.
class AmerStorageCurrencyRater {
public:
    explicit AmerStorageCurrencyRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerStorageCurrencyInput& in) const;
    double rateLevyByAge(const AmerStorageCurrencyInput& in) const;
    double rateExcess(const AmerStorageCurrencyInput& in) const;
    double rateCommissionForTerm(const AmerStorageCurrencyInput& in) const;
    double rateExcessForTerm(const AmerStorageCurrencyInput& in) const;
    double rateBrokerageForPeril(const AmerStorageCurrencyInput& in) const;
    std::vector<std::string> validate(const AmerStorageCurrencyInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
