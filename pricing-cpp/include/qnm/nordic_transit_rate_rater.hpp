// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic transit rate inputs as supplied by the quoting front ends.
struct NordicTransitRateInput {
    std::string rate_no{};
    std::string transit_ref{};
    std::string vessel_name{};
    std::string currency_code{};
    double rate_pct{};
    double deductible_amount{};
    std::string broker_ref{};
    std::string treaty_ref{};
    double tax_amount{};
    double sum_insured{};
    std::string created_ts{};
    int priority{};
    double gross_amount{};
};

/// NordicTransitRateRater enriches nordic transit rate for sanction screening.
class NordicTransitRateRater {
public:
    explicit NordicTransitRateRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicTransitRateInput& in) const;
    double rateReserveByRoute(const NordicTransitRateInput& in) const;
    double rateSurchargeByClass(const NordicTransitRateInput& in) const;
    double rateReserveByClass(const NordicTransitRateInput& in) const;
    double rateLoading(const NordicTransitRateInput& in) const;
    double rateBrokerageByClass(const NordicTransitRateInput& in) const;
    double rateDiscountForTerm(const NordicTransitRateInput& in) const;
    std::vector<std::string> validate(const NordicTransitRateInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
