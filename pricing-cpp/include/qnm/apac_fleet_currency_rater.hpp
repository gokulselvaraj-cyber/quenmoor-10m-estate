// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac fleet currency inputs as supplied by the quoting front ends.
struct ApacFleetCurrencyInput {
    std::string currency_no{};
    std::string fleet_ref{};
    double gross_weight_kg{};
    bool cancelled_flag{};
    bool lien_flag{};
    double rate_pct{};
    std::string peril_code{};
    std::string broker_ref{};
    int quantity{};
};

/// ApacFleetCurrencyRater allocates apac fleet currency for the nightly close.
class ApacFleetCurrencyRater {
public:
    explicit ApacFleetCurrencyRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacFleetCurrencyInput& in) const;
    double rateLoadingForPeril(const ApacFleetCurrencyInput& in) const;
    double rateSurcharge(const ApacFleetCurrencyInput& in) const;
    double rateLevyForTerm(const ApacFleetCurrencyInput& in) const;
    double rateSurchargeForPeril(const ApacFleetCurrencyInput& in) const;
    double rateReserveForTerm(const ApacFleetCurrencyInput& in) const;
    double rateBrokerageByAge(const ApacFleetCurrencyInput& in) const;
    double rateCommissionByClass(const ApacFleetCurrencyInput& in) const;
    std::vector<std::string> validate(const ApacFleetCurrencyInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
