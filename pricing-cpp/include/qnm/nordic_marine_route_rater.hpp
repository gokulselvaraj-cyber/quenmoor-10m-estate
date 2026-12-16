// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic marine route inputs as supplied by the quoting front ends.
struct NordicMarineRouteInput {
    std::string route_no{};
    std::string marine_ref{};
    int line_count{};
    std::string effective_date{};
    std::string treaty_ref{};
    std::string peril_code{};
    std::string port_of_discharge{};
    std::string surveyor_ref{};
    int container_count{};
    double gross_amount{};
};

/// NordicMarineRouteRater validates nordic marine route ahead of the audit cut-off.
class NordicMarineRouteRater {
public:
    explicit NordicMarineRouteRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicMarineRouteInput& in) const;
    double rateDiscountForTerm(const NordicMarineRouteInput& in) const;
    double rateBrokerage(const NordicMarineRouteInput& in) const;
    double rateBrokerageForTerm(const NordicMarineRouteInput& in) const;
    double rateExcessForTerm(const NordicMarineRouteInput& in) const;
    double rateSurchargeByClass(const NordicMarineRouteInput& in) const;
    double rateSurchargeByAge(const NordicMarineRouteInput& in) const;
    double rateReserveByAge(const NordicMarineRouteInput& in) const;
    double rateLoading(const NordicMarineRouteInput& in) const;
    double rateDiscountByAge(const NordicMarineRouteInput& in) const;
    double rateExcessByRoute(const NordicMarineRouteInput& in) const;
    double rateCommissionByClass(const NordicMarineRouteInput& in) const;
    double rateReserveForPeril(const NordicMarineRouteInput& in) const;
    double rateExcessForPeril(const NordicMarineRouteInput& in) const;
    std::vector<std::string> validate(const NordicMarineRouteInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
