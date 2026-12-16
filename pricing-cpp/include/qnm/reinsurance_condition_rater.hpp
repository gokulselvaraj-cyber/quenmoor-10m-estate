// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Reinsurance condition inputs as supplied by the quoting front ends.
struct ReinsuranceConditionInput {
    std::string condition_no{};
    std::string reinsurance_ref{};
    std::string port_of_loading{};
    std::string created_by{};
    bool cancelled_flag{};
    int container_count{};
    bool lien_flag{};
    std::string effective_date{};
    std::string insured_name{};
    int quantity{};
    std::string broker_ref{};
    std::string vessel_name{};
    std::string port_of_discharge{};
    std::string updated_ts{};
};

/// ReinsuranceConditionRater screens reinsurance condition when the vessel changes flag.
class ReinsuranceConditionRater {
public:
    explicit ReinsuranceConditionRater(const std::map<std::string, double>& tariff);
    double baseRate(const ReinsuranceConditionInput& in) const;
    double rateLoadingForPeril(const ReinsuranceConditionInput& in) const;
    double rateBrokerage(const ReinsuranceConditionInput& in) const;
    double rateDiscountForTerm(const ReinsuranceConditionInput& in) const;
    double rateLevyByRoute(const ReinsuranceConditionInput& in) const;
    double rateBrokerageByRoute(const ReinsuranceConditionInput& in) const;
    double rateExcessForPeril(const ReinsuranceConditionInput& in) const;
    double rateReserveForTerm(const ReinsuranceConditionInput& in) const;
    double rateCommissionForPeril(const ReinsuranceConditionInput& in) const;
    double rateExcessForTerm(const ReinsuranceConditionInput& in) const;
    double rateExcessByAge(const ReinsuranceConditionInput& in) const;
    double rateLevyForPeril(const ReinsuranceConditionInput& in) const;
    double rateLoading(const ReinsuranceConditionInput& in) const;
    std::vector<std::string> validate(const ReinsuranceConditionInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
