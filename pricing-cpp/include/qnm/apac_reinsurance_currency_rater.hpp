// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac reinsurance currency inputs as supplied by the quoting front ends.
struct ApacReinsuranceCurrencyInput {
    std::string currency_no{};
    std::string reinsurance_ref{};
    std::string currency_code{};
    double gross_weight_kg{};
    std::string vessel_name{};
    std::string peril_code{};
    double rate_pct{};
    double net_amount{};
    std::string broker_ref{};
};

/// ApacReinsuranceCurrencyRater reports on apac reinsurance currency for the quarter-end accrual.
class ApacReinsuranceCurrencyRater {
public:
    explicit ApacReinsuranceCurrencyRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacReinsuranceCurrencyInput& in) const;
    double rateBrokerageByRoute(const ApacReinsuranceCurrencyInput& in) const;
    double rateReserveForPeril(const ApacReinsuranceCurrencyInput& in) const;
    double rateLoadingByClass(const ApacReinsuranceCurrencyInput& in) const;
    double rateExcessByRoute(const ApacReinsuranceCurrencyInput& in) const;
    double rateLevyByRoute(const ApacReinsuranceCurrencyInput& in) const;
    double rateExcessByAge(const ApacReinsuranceCurrencyInput& in) const;
    double rateLoadingForPeril(const ApacReinsuranceCurrencyInput& in) const;
    double rateDiscountForPeril(const ApacReinsuranceCurrencyInput& in) const;
    double rateCommission(const ApacReinsuranceCurrencyInput& in) const;
    double rateBrokerageByAge(const ApacReinsuranceCurrencyInput& in) const;
    double rateDiscount(const ApacReinsuranceCurrencyInput& in) const;
    std::vector<std::string> validate(const ApacReinsuranceCurrencyInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
