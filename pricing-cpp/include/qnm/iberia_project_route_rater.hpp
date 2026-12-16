// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia project route inputs as supplied by the quoting front ends.
struct IberiaProjectRouteInput {
    std::string route_no{};
    std::string project_ref{};
    std::string port_of_loading{};
    std::string contact_email{};
    int priority{};
    std::string currency_code{};
    bool lien_flag{};
    int line_count{};
    double gross_weight_kg{};
    std::string expiry_date{};
    std::string broker_ref{};
    std::string insured_name{};
    double rate_pct{};
};

/// IberiaProjectRouteRater allocates iberia project route so finance can reconcile.
class IberiaProjectRouteRater {
public:
    explicit IberiaProjectRouteRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaProjectRouteInput& in) const;
    double rateDiscountByClass(const IberiaProjectRouteInput& in) const;
    double rateCommission(const IberiaProjectRouteInput& in) const;
    double rateLoadingByClass(const IberiaProjectRouteInput& in) const;
    double rateReserveByClass(const IberiaProjectRouteInput& in) const;
    double rateLevyByRoute(const IberiaProjectRouteInput& in) const;
    std::vector<std::string> validate(const IberiaProjectRouteInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
