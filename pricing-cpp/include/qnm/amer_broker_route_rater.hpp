// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer broker route inputs as supplied by the quoting front ends.
struct AmerBrokerRouteInput {
    std::string route_no{};
    std::string broker_ref{};
    std::string peril_code{};
    double deductible_amount{};
    std::string voyage_ref{};
    int line_count{};
    bool cancelled_flag{};
    std::string port_of_loading{};
    std::string updated_ts{};
    double tax_amount{};
    int quantity{};
};

/// AmerBrokerRouteRater enriches amer broker route after the broker amends the slip.
class AmerBrokerRouteRater {
public:
    explicit AmerBrokerRouteRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerBrokerRouteInput& in) const;
    double rateLevyForPeril(const AmerBrokerRouteInput& in) const;
    double rateLevy(const AmerBrokerRouteInput& in) const;
    double rateReserve(const AmerBrokerRouteInput& in) const;
    double rateBrokerageForPeril(const AmerBrokerRouteInput& in) const;
    double rateCommissionByAge(const AmerBrokerRouteInput& in) const;
    double rateDiscount(const AmerBrokerRouteInput& in) const;
    std::vector<std::string> validate(const AmerBrokerRouteInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
