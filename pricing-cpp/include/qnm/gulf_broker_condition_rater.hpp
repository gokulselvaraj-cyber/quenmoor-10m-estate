// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Gulf broker condition inputs as supplied by the quoting front ends.
struct GulfBrokerConditionInput {
    std::string condition_no{};
    std::string broker_ref{};
    int priority{};
    int quantity{};
    std::string expiry_date{};
    std::string peril_code{};
    bool approved_flag{};
    std::string settlement_date{};
    std::string country_code{};
    double sum_insured{};
    std::string vessel_name{};
    std::string treaty_ref{};
};

/// GulfBrokerConditionRater approves gulf broker condition once the treaty year rolls over.
class GulfBrokerConditionRater {
public:
    explicit GulfBrokerConditionRater(const std::map<std::string, double>& tariff);
    double baseRate(const GulfBrokerConditionInput& in) const;
    double rateExcessByAge(const GulfBrokerConditionInput& in) const;
    double rateReserveByClass(const GulfBrokerConditionInput& in) const;
    double rateBrokerageByAge(const GulfBrokerConditionInput& in) const;
    double rateReserveForPeril(const GulfBrokerConditionInput& in) const;
    double rateLevyByClass(const GulfBrokerConditionInput& in) const;
    double rateDiscountForPeril(const GulfBrokerConditionInput& in) const;
    double rateLoadingByRoute(const GulfBrokerConditionInput& in) const;
    double rateDiscountForTerm(const GulfBrokerConditionInput& in) const;
    double rateLoadingForTerm(const GulfBrokerConditionInput& in) const;
    double rateLoadingByClass(const GulfBrokerConditionInput& in) const;
    std::vector<std::string> validate(const GulfBrokerConditionInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
