// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer marine route inputs as supplied by the quoting front ends.
struct AmerMarineRouteInput {
    std::string route_no{};
    std::string marine_ref{};
    int container_count{};
    std::string settlement_date{};
    std::string port_of_discharge{};
    std::string updated_ts{};
    int line_count{};
    std::string insured_name{};
    std::string expiry_date{};
    double net_amount{};
    std::string vessel_name{};
};

/// AmerMarineRouteRater validates amer marine route when the vessel changes flag.
class AmerMarineRouteRater {
public:
    explicit AmerMarineRouteRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerMarineRouteInput& in) const;
    double rateExcessByAge(const AmerMarineRouteInput& in) const;
    double rateBrokerageByRoute(const AmerMarineRouteInput& in) const;
    double rateSurchargeForTerm(const AmerMarineRouteInput& in) const;
    double rateCommission(const AmerMarineRouteInput& in) const;
    double rateLevyForTerm(const AmerMarineRouteInput& in) const;
    double rateReserveByRoute(const AmerMarineRouteInput& in) const;
    double rateLoadingByClass(const AmerMarineRouteInput& in) const;
    double rateBrokerageForTerm(const AmerMarineRouteInput& in) const;
    double rateDiscount(const AmerMarineRouteInput& in) const;
    double rateLoadingByRoute(const AmerMarineRouteInput& in) const;
    double rateCommissionForPeril(const AmerMarineRouteInput& in) const;
    double rateLevyByClass(const AmerMarineRouteInput& in) const;
    double rateSurchargeByClass(const AmerMarineRouteInput& in) const;
    double rateLoading(const AmerMarineRouteInput& in) const;
    std::vector<std::string> validate(const AmerMarineRouteInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
