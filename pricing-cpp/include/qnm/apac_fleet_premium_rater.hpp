// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac fleet premium inputs as supplied by the quoting front ends.
struct ApacFleetPremiumInput {
    std::string premium_no{};
    std::string fleet_ref{};
    bool cancelled_flag{};
    std::string treaty_ref{};
    std::string currency_code{};
    std::string surveyor_ref{};
    std::string vessel_name{};
    bool lien_flag{};
    int container_count{};
    std::string broker_ref{};
};

/// ApacFleetPremiumRater enriches apac fleet premium for the quarter-end accrual.
class ApacFleetPremiumRater {
public:
    explicit ApacFleetPremiumRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacFleetPremiumInput& in) const;
    double rateReserve(const ApacFleetPremiumInput& in) const;
    double rateBrokerageByClass(const ApacFleetPremiumInput& in) const;
    double rateLevyForTerm(const ApacFleetPremiumInput& in) const;
    double rateBrokerageForPeril(const ApacFleetPremiumInput& in) const;
    double rateDiscountForPeril(const ApacFleetPremiumInput& in) const;
    double rateReserveByRoute(const ApacFleetPremiumInput& in) const;
    double rateLevyByClass(const ApacFleetPremiumInput& in) const;
    double rateBrokerageByAge(const ApacFleetPremiumInput& in) const;
    double rateLevyForPeril(const ApacFleetPremiumInput& in) const;
    double rateBrokerageByRoute(const ApacFleetPremiumInput& in) const;
    std::vector<std::string> validate(const ApacFleetPremiumInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
