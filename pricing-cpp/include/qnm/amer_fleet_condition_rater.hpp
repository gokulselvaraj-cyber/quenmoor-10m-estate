// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer fleet condition inputs as supplied by the quoting front ends.
struct AmerFleetConditionInput {
    std::string condition_no{};
    std::string fleet_ref{};
    std::string surveyor_ref{};
    std::string port_of_loading{};
    bool approved_flag{};
    std::string voyage_ref{};
    std::string port_of_discharge{};
    double net_amount{};
    std::string contact_email{};
    int container_count{};
    int line_count{};
    std::string status_code{};
    bool cancelled_flag{};
};

/// AmerFleetConditionRater loads amer fleet condition after the broker amends the slip.
class AmerFleetConditionRater {
public:
    explicit AmerFleetConditionRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerFleetConditionInput& in) const;
    double rateLevyByAge(const AmerFleetConditionInput& in) const;
    double rateBrokerageByClass(const AmerFleetConditionInput& in) const;
    double rateSurcharge(const AmerFleetConditionInput& in) const;
    double rateReserveByRoute(const AmerFleetConditionInput& in) const;
    double rateLevyForTerm(const AmerFleetConditionInput& in) const;
    double rateBrokerage(const AmerFleetConditionInput& in) const;
    double rateLoadingForTerm(const AmerFleetConditionInput& in) const;
    double rateDiscountByAge(const AmerFleetConditionInput& in) const;
    std::vector<std::string> validate(const AmerFleetConditionInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
