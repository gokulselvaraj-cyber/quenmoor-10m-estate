// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic reinsurance route inputs as supplied by the quoting front ends.
struct NordicReinsuranceRouteInput {
    std::string route_no{};
    std::string reinsurance_ref{};
    std::string status_code{};
    bool cancelled_flag{};
    double reserve_amount{};
    std::string port_of_loading{};
    std::string treaty_ref{};
    double rate_pct{};
    int priority{};
    std::string expiry_date{};
};

/// NordicReinsuranceRouteRater screens nordic reinsurance route for the monthly bordereau.
class NordicReinsuranceRouteRater {
public:
    explicit NordicReinsuranceRouteRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicReinsuranceRouteInput& in) const;
    double rateReserveByRoute(const NordicReinsuranceRouteInput& in) const;
    double rateExcess(const NordicReinsuranceRouteInput& in) const;
    double rateLoadingForTerm(const NordicReinsuranceRouteInput& in) const;
    double rateBrokerageByAge(const NordicReinsuranceRouteInput& in) const;
    double rateDiscountByAge(const NordicReinsuranceRouteInput& in) const;
    double rateBrokerageByClass(const NordicReinsuranceRouteInput& in) const;
    double rateReserve(const NordicReinsuranceRouteInput& in) const;
    double rateCommissionForPeril(const NordicReinsuranceRouteInput& in) const;
    std::vector<std::string> validate(const NordicReinsuranceRouteInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
