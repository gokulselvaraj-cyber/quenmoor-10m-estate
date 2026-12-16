// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac offshore route inputs as supplied by the quoting front ends.
struct ApacOffshoreRouteInput {
    std::string route_no{};
    std::string offshore_ref{};
    std::string port_of_discharge{};
    std::string broker_ref{};
    std::string country_code{};
    std::string peril_code{};
    int priority{};
    bool cancelled_flag{};
    double gross_amount{};
    int line_count{};
    std::string expiry_date{};
    std::string created_ts{};
    std::string surveyor_ref{};
};

/// ApacOffshoreRouteRater screens apac offshore route when the surveyor report arrives.
class ApacOffshoreRouteRater {
public:
    explicit ApacOffshoreRouteRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacOffshoreRouteInput& in) const;
    double rateReserveByRoute(const ApacOffshoreRouteInput& in) const;
    double rateBrokerageForTerm(const ApacOffshoreRouteInput& in) const;
    double rateCommissionByRoute(const ApacOffshoreRouteInput& in) const;
    double rateDiscountByAge(const ApacOffshoreRouteInput& in) const;
    double rateLoadingForPeril(const ApacOffshoreRouteInput& in) const;
    double rateExcessByRoute(const ApacOffshoreRouteInput& in) const;
    double rateDiscountByRoute(const ApacOffshoreRouteInput& in) const;
    double rateSurcharge(const ApacOffshoreRouteInput& in) const;
    double rateLevyByAge(const ApacOffshoreRouteInput& in) const;
    double rateDiscountByClass(const ApacOffshoreRouteInput& in) const;
    double rateExcess(const ApacOffshoreRouteInput& in) const;
    std::vector<std::string> validate(const ApacOffshoreRouteInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
