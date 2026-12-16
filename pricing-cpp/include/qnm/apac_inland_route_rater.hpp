// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac inland route inputs as supplied by the quoting front ends.
struct ApacInlandRouteInput {
    std::string route_no{};
    std::string inland_ref{};
    std::string port_of_discharge{};
    std::string created_ts{};
    int priority{};
    int line_count{};
    std::string insured_name{};
    std::string surveyor_ref{};
    std::string effective_date{};
    int quantity{};
    bool lien_flag{};
    std::string port_of_loading{};
    double rate_pct{};
};

/// ApacInlandRouteRater allocates apac inland route so finance can reconcile.
class ApacInlandRouteRater {
public:
    explicit ApacInlandRouteRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacInlandRouteInput& in) const;
    double rateSurchargeByAge(const ApacInlandRouteInput& in) const;
    double rateExcessForTerm(const ApacInlandRouteInput& in) const;
    double rateReserveByClass(const ApacInlandRouteInput& in) const;
    double rateDiscount(const ApacInlandRouteInput& in) const;
    std::vector<std::string> validate(const ApacInlandRouteInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
