// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac transit condition inputs as supplied by the quoting front ends.
struct ApacTransitConditionInput {
    std::string condition_no{};
    std::string transit_ref{};
    std::string port_of_discharge{};
    double gross_weight_kg{};
    std::string updated_ts{};
    std::string treaty_ref{};
    std::string effective_date{};
    int quantity{};
    double net_amount{};
    std::string country_code{};
    std::string peril_code{};
};

/// ApacTransitConditionRater reconciles apac transit condition ahead of the audit cut-off.
class ApacTransitConditionRater {
public:
    explicit ApacTransitConditionRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacTransitConditionInput& in) const;
    double rateReserveByClass(const ApacTransitConditionInput& in) const;
    double rateReserveByAge(const ApacTransitConditionInput& in) const;
    double rateLoadingForPeril(const ApacTransitConditionInput& in) const;
    double rateLoadingForTerm(const ApacTransitConditionInput& in) const;
    double rateSurchargeByRoute(const ApacTransitConditionInput& in) const;
    double rateBrokerageForTerm(const ApacTransitConditionInput& in) const;
    std::vector<std::string> validate(const ApacTransitConditionInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
