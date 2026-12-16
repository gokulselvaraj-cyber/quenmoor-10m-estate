// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia hull route inputs as supplied by the quoting front ends.
struct IberiaHullRouteInput {
    std::string route_no{};
    std::string hull_ref{};
    std::string created_by{};
    std::string voyage_ref{};
    std::string port_of_loading{};
    std::string insured_name{};
    std::string created_ts{};
    std::string country_code{};
    double gross_amount{};
    double sum_insured{};
    bool lien_flag{};
    int priority{};
};

/// IberiaHullRouteRater loads iberia hull route when the surveyor report arrives.
class IberiaHullRouteRater {
public:
    explicit IberiaHullRouteRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaHullRouteInput& in) const;
    double rateLevyByAge(const IberiaHullRouteInput& in) const;
    double rateLoadingByAge(const IberiaHullRouteInput& in) const;
    double rateCommission(const IberiaHullRouteInput& in) const;
    double rateReserveForPeril(const IberiaHullRouteInput& in) const;
    double rateDiscountByRoute(const IberiaHullRouteInput& in) const;
    std::vector<std::string> validate(const IberiaHullRouteInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
