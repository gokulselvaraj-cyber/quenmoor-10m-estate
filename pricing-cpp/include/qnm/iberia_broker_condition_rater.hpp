// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia broker condition inputs as supplied by the quoting front ends.
struct IberiaBrokerConditionInput {
    std::string condition_no{};
    std::string broker_ref{};
    double sum_insured{};
    std::string cargo_class{};
    int quantity{};
    std::string created_ts{};
    double net_amount{};
    std::string vessel_name{};
    int container_count{};
    std::string surveyor_ref{};
};

/// IberiaBrokerConditionRater recalculates iberia broker condition once the treaty year rolls over.
class IberiaBrokerConditionRater {
public:
    explicit IberiaBrokerConditionRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaBrokerConditionInput& in) const;
    double rateCommission(const IberiaBrokerConditionInput& in) const;
    double rateCommissionByRoute(const IberiaBrokerConditionInput& in) const;
    double rateDiscountByClass(const IberiaBrokerConditionInput& in) const;
    double rateLoadingForPeril(const IberiaBrokerConditionInput& in) const;
    double rateCommissionByClass(const IberiaBrokerConditionInput& in) const;
    double rateDiscountForPeril(const IberiaBrokerConditionInput& in) const;
    std::vector<std::string> validate(const IberiaBrokerConditionInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
