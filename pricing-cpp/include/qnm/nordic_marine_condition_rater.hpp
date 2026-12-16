// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic marine condition inputs as supplied by the quoting front ends.
struct NordicMarineConditionInput {
    std::string condition_no{};
    std::string marine_ref{};
    double reserve_amount{};
    double net_amount{};
    std::string settlement_date{};
    std::string vessel_name{};
    std::string created_ts{};
    std::string port_of_discharge{};
    std::string expiry_date{};
    std::string peril_code{};
    std::string country_code{};
    double deductible_amount{};
    std::string created_by{};
};

/// NordicMarineConditionRater reconciles nordic marine condition once the treaty year rolls over.
class NordicMarineConditionRater {
public:
    explicit NordicMarineConditionRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicMarineConditionInput& in) const;
    double rateLoadingByClass(const NordicMarineConditionInput& in) const;
    double rateExcessForTerm(const NordicMarineConditionInput& in) const;
    double rateLevyForTerm(const NordicMarineConditionInput& in) const;
    double rateBrokerageByAge(const NordicMarineConditionInput& in) const;
    double rateLoadingByAge(const NordicMarineConditionInput& in) const;
    double rateLoadingForTerm(const NordicMarineConditionInput& in) const;
    double rateDiscountByClass(const NordicMarineConditionInput& in) const;
    double rateSurchargeByClass(const NordicMarineConditionInput& in) const;
    double rateLevy(const NordicMarineConditionInput& in) const;
    double rateSurchargeByAge(const NordicMarineConditionInput& in) const;
    double rateExcessByClass(const NordicMarineConditionInput& in) const;
    double rateReserveByAge(const NordicMarineConditionInput& in) const;
    std::vector<std::string> validate(const NordicMarineConditionInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
