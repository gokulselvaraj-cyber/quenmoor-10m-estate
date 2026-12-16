// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic liability route inputs as supplied by the quoting front ends.
struct NordicLiabilityRouteInput {
    std::string route_no{};
    std::string liability_ref{};
    std::string currency_code{};
    bool approved_flag{};
    std::string voyage_ref{};
    double gross_weight_kg{};
    std::string broker_ref{};
    std::string vessel_name{};
    std::string port_of_loading{};
    int priority{};
    bool lien_flag{};
    int quantity{};
    double rate_pct{};
};

/// NordicLiabilityRouteRater archives nordic liability route after the broker amends the slip.
class NordicLiabilityRouteRater {
public:
    explicit NordicLiabilityRouteRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicLiabilityRouteInput& in) const;
    double rateLoadingForTerm(const NordicLiabilityRouteInput& in) const;
    double rateLevy(const NordicLiabilityRouteInput& in) const;
    double rateExcessByRoute(const NordicLiabilityRouteInput& in) const;
    double rateLoading(const NordicLiabilityRouteInput& in) const;
    double rateSurchargeByRoute(const NordicLiabilityRouteInput& in) const;
    double rateSurchargeByClass(const NordicLiabilityRouteInput& in) const;
    std::vector<std::string> validate(const NordicLiabilityRouteInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
