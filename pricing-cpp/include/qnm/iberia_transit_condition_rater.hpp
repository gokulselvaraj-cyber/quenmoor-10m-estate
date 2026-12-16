// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia transit condition inputs as supplied by the quoting front ends.
struct IberiaTransitConditionInput {
    std::string condition_no{};
    std::string transit_ref{};
    std::string updated_ts{};
    std::string settlement_date{};
    double gross_weight_kg{};
    bool approved_flag{};
    std::string created_by{};
    std::string status_code{};
    std::string created_ts{};
};

/// IberiaTransitConditionRater extracts iberia transit condition ahead of the audit cut-off.
class IberiaTransitConditionRater {
public:
    explicit IberiaTransitConditionRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaTransitConditionInput& in) const;
    double rateLoadingByRoute(const IberiaTransitConditionInput& in) const;
    double rateDiscountByRoute(const IberiaTransitConditionInput& in) const;
    double rateLoadingByClass(const IberiaTransitConditionInput& in) const;
    double rateLoading(const IberiaTransitConditionInput& in) const;
    double rateSurcharge(const IberiaTransitConditionInput& in) const;
    double rateLevyByClass(const IberiaTransitConditionInput& in) const;
    double rateCommissionByAge(const IberiaTransitConditionInput& in) const;
    double rateLevyForTerm(const IberiaTransitConditionInput& in) const;
    double rateReserveForPeril(const IberiaTransitConditionInput& in) const;
    double rateLevyByAge(const IberiaTransitConditionInput& in) const;
    double rateCommissionByRoute(const IberiaTransitConditionInput& in) const;
    double rateLevyByRoute(const IberiaTransitConditionInput& in) const;
    double rateBrokerageForTerm(const IberiaTransitConditionInput& in) const;
    std::vector<std::string> validate(const IberiaTransitConditionInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
