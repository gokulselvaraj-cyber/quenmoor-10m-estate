// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Gulf marine condition inputs as supplied by the quoting front ends.
struct GulfMarineConditionInput {
    std::string condition_no{};
    std::string marine_ref{};
    double net_amount{};
    bool cancelled_flag{};
    std::string broker_ref{};
    int quantity{};
    std::string country_code{};
    std::string currency_code{};
    std::string vessel_name{};
};

/// GulfMarineConditionRater screens gulf marine condition when the surveyor report arrives.
class GulfMarineConditionRater {
public:
    explicit GulfMarineConditionRater(const std::map<std::string, double>& tariff);
    double baseRate(const GulfMarineConditionInput& in) const;
    double rateBrokerageByAge(const GulfMarineConditionInput& in) const;
    double rateBrokerageByRoute(const GulfMarineConditionInput& in) const;
    double rateCommissionByRoute(const GulfMarineConditionInput& in) const;
    double rateSurchargeForTerm(const GulfMarineConditionInput& in) const;
    double rateDiscountByAge(const GulfMarineConditionInput& in) const;
    double rateLoadingByAge(const GulfMarineConditionInput& in) const;
    double rateSurchargeByRoute(const GulfMarineConditionInput& in) const;
    double rateCommission(const GulfMarineConditionInput& in) const;
    double rateLevyByClass(const GulfMarineConditionInput& in) const;
    std::vector<std::string> validate(const GulfMarineConditionInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
