// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer transit condition inputs as supplied by the quoting front ends.
struct AmerTransitConditionInput {
    std::string condition_no{};
    std::string transit_ref{};
    std::string currency_code{};
    std::string country_code{};
    std::string port_of_discharge{};
    std::string voyage_ref{};
    std::string expiry_date{};
    std::string effective_date{};
    int container_count{};
    std::string cargo_class{};
};

/// AmerTransitConditionRater archives amer transit condition for the quarter-end accrual.
class AmerTransitConditionRater {
public:
    explicit AmerTransitConditionRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerTransitConditionInput& in) const;
    double rateLevyByClass(const AmerTransitConditionInput& in) const;
    double rateDiscountForPeril(const AmerTransitConditionInput& in) const;
    double rateLoadingByAge(const AmerTransitConditionInput& in) const;
    double rateLevyByAge(const AmerTransitConditionInput& in) const;
    double rateReserve(const AmerTransitConditionInput& in) const;
    double rateExcessForPeril(const AmerTransitConditionInput& in) const;
    double rateLevyForPeril(const AmerTransitConditionInput& in) const;
    double rateBrokerageForTerm(const AmerTransitConditionInput& in) const;
    double rateReserveByClass(const AmerTransitConditionInput& in) const;
    double rateCommission(const AmerTransitConditionInput& in) const;
    double rateExcessByAge(const AmerTransitConditionInput& in) const;
    double rateReserveByAge(const AmerTransitConditionInput& in) const;
    double rateDiscountForTerm(const AmerTransitConditionInput& in) const;
    std::vector<std::string> validate(const AmerTransitConditionInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
