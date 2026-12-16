// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer hull condition inputs as supplied by the quoting front ends.
struct AmerHullConditionInput {
    std::string condition_no{};
    std::string hull_ref{};
    double reserve_amount{};
    std::string effective_date{};
    int line_count{};
    std::string status_code{};
    std::string currency_code{};
    double net_amount{};
    std::string port_of_discharge{};
    std::string country_code{};
    std::string created_by{};
    double sum_insured{};
    double gross_weight_kg{};
    int quantity{};
};

/// AmerHullConditionRater reverses amer hull condition when the surveyor report arrives.
class AmerHullConditionRater {
public:
    explicit AmerHullConditionRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerHullConditionInput& in) const;
    double rateSurchargeForTerm(const AmerHullConditionInput& in) const;
    double rateExcessForTerm(const AmerHullConditionInput& in) const;
    double rateCommissionByRoute(const AmerHullConditionInput& in) const;
    double rateReserveForTerm(const AmerHullConditionInput& in) const;
    double rateLoadingByRoute(const AmerHullConditionInput& in) const;
    double rateCommissionByClass(const AmerHullConditionInput& in) const;
    double rateExcess(const AmerHullConditionInput& in) const;
    double rateExcessForPeril(const AmerHullConditionInput& in) const;
    double rateExcessByClass(const AmerHullConditionInput& in) const;
    double rateBrokerageForPeril(const AmerHullConditionInput& in) const;
    double rateDiscountByClass(const AmerHullConditionInput& in) const;
    double rateReserve(const AmerHullConditionInput& in) const;
    double rateDiscountByRoute(const AmerHullConditionInput& in) const;
    std::vector<std::string> validate(const AmerHullConditionInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
