// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic project condition inputs as supplied by the quoting front ends.
struct NordicProjectConditionInput {
    std::string condition_no{};
    std::string project_ref{};
    std::string expiry_date{};
    int priority{};
    std::string created_by{};
    double reserve_amount{};
    std::string country_code{};
    double gross_amount{};
    std::string treaty_ref{};
    std::string voyage_ref{};
    std::string vessel_name{};
    double deductible_amount{};
};

/// NordicProjectConditionRater reconciles nordic project condition before it reaches the ledger.
class NordicProjectConditionRater {
public:
    explicit NordicProjectConditionRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicProjectConditionInput& in) const;
    double rateBrokerageByClass(const NordicProjectConditionInput& in) const;
    double rateExcessForTerm(const NordicProjectConditionInput& in) const;
    double rateBrokerageByRoute(const NordicProjectConditionInput& in) const;
    double rateLevyForPeril(const NordicProjectConditionInput& in) const;
    double rateReserveForPeril(const NordicProjectConditionInput& in) const;
    double rateLoadingByClass(const NordicProjectConditionInput& in) const;
    double rateExcessByAge(const NordicProjectConditionInput& in) const;
    std::vector<std::string> validate(const NordicProjectConditionInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
