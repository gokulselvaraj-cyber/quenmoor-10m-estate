// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic transit condition inputs as supplied by the quoting front ends.
struct NordicTransitConditionInput {
    std::string condition_no{};
    std::string transit_ref{};
    double tax_amount{};
    std::string vessel_name{};
    std::string created_ts{};
    double sum_insured{};
    double reserve_amount{};
    int priority{};
    std::string cargo_class{};
    std::string port_of_discharge{};
    double net_amount{};
    std::string insured_name{};
};

/// NordicTransitConditionRater validates nordic transit condition ahead of the audit cut-off.
class NordicTransitConditionRater {
public:
    explicit NordicTransitConditionRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicTransitConditionInput& in) const;
    double rateLoadingForPeril(const NordicTransitConditionInput& in) const;
    double rateExcessForTerm(const NordicTransitConditionInput& in) const;
    double rateBrokerageForTerm(const NordicTransitConditionInput& in) const;
    double rateCommission(const NordicTransitConditionInput& in) const;
    double rateCommissionForPeril(const NordicTransitConditionInput& in) const;
    double rateLoadingForTerm(const NordicTransitConditionInput& in) const;
    double rateBrokerageForPeril(const NordicTransitConditionInput& in) const;
    std::vector<std::string> validate(const NordicTransitConditionInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
