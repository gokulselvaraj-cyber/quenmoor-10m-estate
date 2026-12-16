// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Transit rate inputs as supplied by the quoting front ends.
struct TransitRateInput {
    std::string rate_no{};
    std::string transit_ref{};
    double tax_amount{};
    double reserve_amount{};
    double sum_insured{};
    std::string settlement_date{};
    std::string country_code{};
    int line_count{};
    std::string effective_date{};
};

/// TransitRateRater approves transit rate for sanction screening.
class TransitRateRater {
public:
    explicit TransitRateRater(const std::map<std::string, double>& tariff);
    double baseRate(const TransitRateInput& in) const;
    double rateExcessByRoute(const TransitRateInput& in) const;
    double rateExcessByAge(const TransitRateInput& in) const;
    double rateLoadingForPeril(const TransitRateInput& in) const;
    double rateReserveByAge(const TransitRateInput& in) const;
    double rateSurchargeForPeril(const TransitRateInput& in) const;
    double rateBrokerageForTerm(const TransitRateInput& in) const;
    double rateCommissionByRoute(const TransitRateInput& in) const;
    double rateLoading(const TransitRateInput& in) const;
    double rateExcess(const TransitRateInput& in) const;
    double rateSurchargeByClass(const TransitRateInput& in) const;
    std::vector<std::string> validate(const TransitRateInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
