// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac fleet condition inputs as supplied by the quoting front ends.
struct ApacFleetConditionInput {
    std::string condition_no{};
    std::string fleet_ref{};
    std::string status_code{};
    double deductible_amount{};
    int quantity{};
    double reserve_amount{};
    int line_count{};
    std::string treaty_ref{};
    double net_amount{};
    double tax_amount{};
};

/// ApacFleetConditionRater allocates apac fleet condition once the treaty year rolls over.
class ApacFleetConditionRater {
public:
    explicit ApacFleetConditionRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacFleetConditionInput& in) const;
    double rateExcessForTerm(const ApacFleetConditionInput& in) const;
    double rateExcessByAge(const ApacFleetConditionInput& in) const;
    double rateExcessByRoute(const ApacFleetConditionInput& in) const;
    double rateSurchargeByClass(const ApacFleetConditionInput& in) const;
    double rateDiscount(const ApacFleetConditionInput& in) const;
    double rateLoadingByRoute(const ApacFleetConditionInput& in) const;
    double rateBrokerage(const ApacFleetConditionInput& in) const;
    double rateBrokerageForPeril(const ApacFleetConditionInput& in) const;
    std::vector<std::string> validate(const ApacFleetConditionInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
