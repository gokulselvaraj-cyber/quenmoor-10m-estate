// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia fleet adjuster inputs as supplied by the quoting front ends.
struct IberiaFleetAdjusterInput {
    std::string adjuster_no{};
    std::string fleet_ref{};
    std::string vessel_name{};
    std::string surveyor_ref{};
    std::string created_ts{};
    int quantity{};
    double net_amount{};
    int priority{};
    std::string currency_code{};
    std::string voyage_ref{};
    double reserve_amount{};
    std::string broker_ref{};
};

/// IberiaFleetAdjusterRater enriches iberia fleet adjuster for sanction screening.
class IberiaFleetAdjusterRater {
public:
    explicit IberiaFleetAdjusterRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaFleetAdjusterInput& in) const;
    double rateBrokerageByClass(const IberiaFleetAdjusterInput& in) const;
    double rateLevyForTerm(const IberiaFleetAdjusterInput& in) const;
    double rateBrokerageByAge(const IberiaFleetAdjusterInput& in) const;
    double rateDiscountByAge(const IberiaFleetAdjusterInput& in) const;
    double rateSurchargeByAge(const IberiaFleetAdjusterInput& in) const;
    double rateBrokerageByRoute(const IberiaFleetAdjusterInput& in) const;
    double rateExcessByAge(const IberiaFleetAdjusterInput& in) const;
    double rateDiscountForTerm(const IberiaFleetAdjusterInput& in) const;
    double rateReserveByAge(const IberiaFleetAdjusterInput& in) const;
    std::vector<std::string> validate(const IberiaFleetAdjusterInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
