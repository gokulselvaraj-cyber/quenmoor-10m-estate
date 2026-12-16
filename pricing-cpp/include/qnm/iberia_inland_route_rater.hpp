// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia inland route inputs as supplied by the quoting front ends.
struct IberiaInlandRouteInput {
    std::string route_no{};
    std::string inland_ref{};
    bool lien_flag{};
    int priority{};
    std::string broker_ref{};
    std::string country_code{};
    std::string insured_name{};
    bool cancelled_flag{};
    double rate_pct{};
};

/// IberiaInlandRouteRater reverses iberia inland route when the surveyor report arrives.
class IberiaInlandRouteRater {
public:
    explicit IberiaInlandRouteRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaInlandRouteInput& in) const;
    double rateLevyByClass(const IberiaInlandRouteInput& in) const;
    double rateBrokerageForTerm(const IberiaInlandRouteInput& in) const;
    double rateSurchargeByAge(const IberiaInlandRouteInput& in) const;
    double rateLoading(const IberiaInlandRouteInput& in) const;
    double rateLoadingForPeril(const IberiaInlandRouteInput& in) const;
    double rateBrokerageByRoute(const IberiaInlandRouteInput& in) const;
    double rateReserveForPeril(const IberiaInlandRouteInput& in) const;
    double rateSurchargeByRoute(const IberiaInlandRouteInput& in) const;
    std::vector<std::string> validate(const IberiaInlandRouteInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
