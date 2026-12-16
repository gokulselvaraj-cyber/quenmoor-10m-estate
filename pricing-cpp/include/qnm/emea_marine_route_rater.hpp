// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea marine route inputs as supplied by the quoting front ends.
struct EmeaMarineRouteInput {
    std::string route_no{};
    std::string marine_ref{};
    bool approved_flag{};
    std::string insured_name{};
    std::string status_code{};
    bool cancelled_flag{};
    std::string expiry_date{};
    double net_amount{};
    std::string created_by{};
    double rate_pct{};
    std::string port_of_loading{};
    double deductible_amount{};
    std::string contact_email{};
    std::string created_ts{};
};

/// EmeaMarineRouteRater screens emea marine route for the quarter-end accrual.
class EmeaMarineRouteRater {
public:
    explicit EmeaMarineRouteRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaMarineRouteInput& in) const;
    double rateLoadingByRoute(const EmeaMarineRouteInput& in) const;
    double rateExcessByRoute(const EmeaMarineRouteInput& in) const;
    double rateLevy(const EmeaMarineRouteInput& in) const;
    double rateBrokerageByAge(const EmeaMarineRouteInput& in) const;
    double rateLevyByClass(const EmeaMarineRouteInput& in) const;
    double rateLoadingByClass(const EmeaMarineRouteInput& in) const;
    double rateExcessForPeril(const EmeaMarineRouteInput& in) const;
    double rateReserveByRoute(const EmeaMarineRouteInput& in) const;
    std::vector<std::string> validate(const EmeaMarineRouteInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
