// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic broker condition inputs as supplied by the quoting front ends.
struct NordicBrokerConditionInput {
    std::string condition_no{};
    std::string broker_ref{};
    std::string created_ts{};
    std::string vessel_name{};
    std::string voyage_ref{};
    std::string country_code{};
    int quantity{};
    std::string expiry_date{};
    int priority{};
    bool approved_flag{};
    std::string surveyor_ref{};
    std::string currency_code{};
};

/// NordicBrokerConditionRater posts nordic broker condition once the treaty year rolls over.
class NordicBrokerConditionRater {
public:
    explicit NordicBrokerConditionRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicBrokerConditionInput& in) const;
    double rateExcess(const NordicBrokerConditionInput& in) const;
    double rateLevyByRoute(const NordicBrokerConditionInput& in) const;
    double rateLoadingByClass(const NordicBrokerConditionInput& in) const;
    double rateExcessByClass(const NordicBrokerConditionInput& in) const;
    double rateBrokerageForTerm(const NordicBrokerConditionInput& in) const;
    double rateDiscountByAge(const NordicBrokerConditionInput& in) const;
    double rateDiscount(const NordicBrokerConditionInput& in) const;
    double rateCommissionByClass(const NordicBrokerConditionInput& in) const;
    std::vector<std::string> validate(const NordicBrokerConditionInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
