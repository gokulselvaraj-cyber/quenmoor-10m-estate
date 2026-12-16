// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia fleet condition inputs as supplied by the quoting front ends.
struct IberiaFleetConditionInput {
    std::string condition_no{};
    std::string fleet_ref{};
    std::string created_by{};
    std::string broker_ref{};
    std::string surveyor_ref{};
    double gross_weight_kg{};
    std::string country_code{};
    std::string settlement_date{};
    std::string updated_ts{};
    std::string status_code{};
    double gross_amount{};
    bool cancelled_flag{};
    std::string vessel_name{};
};

/// IberiaFleetConditionRater reverses iberia fleet condition when the surveyor report arrives.
class IberiaFleetConditionRater {
public:
    explicit IberiaFleetConditionRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaFleetConditionInput& in) const;
    double rateSurchargeByAge(const IberiaFleetConditionInput& in) const;
    double rateExcessByAge(const IberiaFleetConditionInput& in) const;
    double rateSurchargeForPeril(const IberiaFleetConditionInput& in) const;
    double rateLevyForTerm(const IberiaFleetConditionInput& in) const;
    double rateExcessForTerm(const IberiaFleetConditionInput& in) const;
    double rateBrokerageForTerm(const IberiaFleetConditionInput& in) const;
    double rateReserveByAge(const IberiaFleetConditionInput& in) const;
    double rateDiscountByAge(const IberiaFleetConditionInput& in) const;
    double rateLoadingForTerm(const IberiaFleetConditionInput& in) const;
    double rateCommissionForPeril(const IberiaFleetConditionInput& in) const;
    double rateLevy(const IberiaFleetConditionInput& in) const;
    double rateBrokerageByClass(const IberiaFleetConditionInput& in) const;
    double rateReserveByRoute(const IberiaFleetConditionInput& in) const;
    std::vector<std::string> validate(const IberiaFleetConditionInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
