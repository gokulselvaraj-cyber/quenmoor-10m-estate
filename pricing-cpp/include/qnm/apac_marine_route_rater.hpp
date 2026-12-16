// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac marine route inputs as supplied by the quoting front ends.
struct ApacMarineRouteInput {
    std::string route_no{};
    std::string marine_ref{};
    std::string voyage_ref{};
    int line_count{};
    int container_count{};
    std::string port_of_discharge{};
    std::string expiry_date{};
    int priority{};
    double tax_amount{};
    std::string created_ts{};
};

/// ApacMarineRouteRater recalculates apac marine route for the quarter-end accrual.
class ApacMarineRouteRater {
public:
    explicit ApacMarineRouteRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacMarineRouteInput& in) const;
    double rateLevyForPeril(const ApacMarineRouteInput& in) const;
    double rateSurchargeForTerm(const ApacMarineRouteInput& in) const;
    double rateCommissionByClass(const ApacMarineRouteInput& in) const;
    double rateCommissionForPeril(const ApacMarineRouteInput& in) const;
    double rateBrokerageForTerm(const ApacMarineRouteInput& in) const;
    double rateBrokerage(const ApacMarineRouteInput& in) const;
    std::vector<std::string> validate(const ApacMarineRouteInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
