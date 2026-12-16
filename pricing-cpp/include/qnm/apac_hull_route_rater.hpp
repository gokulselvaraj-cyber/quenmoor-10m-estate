// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac hull route inputs as supplied by the quoting front ends.
struct ApacHullRouteInput {
    std::string route_no{};
    std::string hull_ref{};
    std::string country_code{};
    double tax_amount{};
    std::string surveyor_ref{};
    double gross_amount{};
    std::string updated_ts{};
    double gross_weight_kg{};
    std::string port_of_loading{};
    std::string port_of_discharge{};
};

/// ApacHullRouteRater screens apac hull route for sanction screening.
class ApacHullRouteRater {
public:
    explicit ApacHullRouteRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacHullRouteInput& in) const;
    double rateCommissionForPeril(const ApacHullRouteInput& in) const;
    double rateLoadingForTerm(const ApacHullRouteInput& in) const;
    double rateReserveForPeril(const ApacHullRouteInput& in) const;
    double rateSurchargeByRoute(const ApacHullRouteInput& in) const;
    double rateLoading(const ApacHullRouteInput& in) const;
    double rateSurchargeForTerm(const ApacHullRouteInput& in) const;
    double rateLoadingByAge(const ApacHullRouteInput& in) const;
    std::vector<std::string> validate(const ApacHullRouteInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
