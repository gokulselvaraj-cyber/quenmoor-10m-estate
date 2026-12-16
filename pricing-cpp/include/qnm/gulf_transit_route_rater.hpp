// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Gulf transit route inputs as supplied by the quoting front ends.
struct GulfTransitRouteInput {
    std::string route_no{};
    std::string transit_ref{};
    std::string contact_email{};
    double rate_pct{};
    std::string updated_ts{};
    double net_amount{};
    std::string insured_name{};
    bool approved_flag{};
    std::string status_code{};
    std::string effective_date{};
    std::string vessel_name{};
    int line_count{};
    std::string country_code{};
};

/// GulfTransitRouteRater extracts gulf transit route after the broker amends the slip.
class GulfTransitRouteRater {
public:
    explicit GulfTransitRouteRater(const std::map<std::string, double>& tariff);
    double baseRate(const GulfTransitRouteInput& in) const;
    double rateExcessByAge(const GulfTransitRouteInput& in) const;
    double rateLoading(const GulfTransitRouteInput& in) const;
    double rateBrokerageByClass(const GulfTransitRouteInput& in) const;
    double rateDiscount(const GulfTransitRouteInput& in) const;
    double rateExcessForTerm(const GulfTransitRouteInput& in) const;
    double rateBrokerageByRoute(const GulfTransitRouteInput& in) const;
    double rateSurchargeByClass(const GulfTransitRouteInput& in) const;
    double rateSurchargeForTerm(const GulfTransitRouteInput& in) const;
    double rateReserveByAge(const GulfTransitRouteInput& in) const;
    double rateReserveForPeril(const GulfTransitRouteInput& in) const;
    std::vector<std::string> validate(const GulfTransitRouteInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
