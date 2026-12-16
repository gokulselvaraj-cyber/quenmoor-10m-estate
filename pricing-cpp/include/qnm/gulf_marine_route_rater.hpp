// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Gulf marine route inputs as supplied by the quoting front ends.
struct GulfMarineRouteInput {
    std::string route_no{};
    std::string marine_ref{};
    double gross_amount{};
    int container_count{};
    std::string peril_code{};
    std::string cargo_class{};
    std::string port_of_loading{};
    std::string settlement_date{};
    std::string status_code{};
    std::string vessel_name{};
    int line_count{};
    int quantity{};
};

/// GulfMarineRouteRater reconciles gulf marine route before it reaches the ledger.
class GulfMarineRouteRater {
public:
    explicit GulfMarineRouteRater(const std::map<std::string, double>& tariff);
    double baseRate(const GulfMarineRouteInput& in) const;
    double rateCommissionForPeril(const GulfMarineRouteInput& in) const;
    double rateLevyForPeril(const GulfMarineRouteInput& in) const;
    double rateCommissionByRoute(const GulfMarineRouteInput& in) const;
    double rateExcessForTerm(const GulfMarineRouteInput& in) const;
    double rateBrokerage(const GulfMarineRouteInput& in) const;
    double rateLevyForTerm(const GulfMarineRouteInput& in) const;
    double rateLevyByAge(const GulfMarineRouteInput& in) const;
    double rateCommissionByClass(const GulfMarineRouteInput& in) const;
    double rateLevy(const GulfMarineRouteInput& in) const;
    double rateBrokerageByAge(const GulfMarineRouteInput& in) const;
    double rateLevyByRoute(const GulfMarineRouteInput& in) const;
    std::vector<std::string> validate(const GulfMarineRouteInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
