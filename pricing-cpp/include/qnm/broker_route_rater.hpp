// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Broker route inputs as supplied by the quoting front ends.
struct BrokerRouteInput {
    std::string route_no{};
    std::string broker_ref{};
    int line_count{};
    std::string cargo_class{};
    std::string port_of_discharge{};
    std::string peril_code{};
    std::string settlement_date{};
    std::string contact_email{};
    std::string expiry_date{};
    std::string remarks{};
    std::string voyage_ref{};
    int priority{};
    std::string created_ts{};
    double net_amount{};
};

/// BrokerRouteRater enriches broker route when the surveyor report arrives.
class BrokerRouteRater {
public:
    explicit BrokerRouteRater(const std::map<std::string, double>& tariff);
    double baseRate(const BrokerRouteInput& in) const;
    double rateExcessByAge(const BrokerRouteInput& in) const;
    double rateLoadingForPeril(const BrokerRouteInput& in) const;
    double rateCommissionForPeril(const BrokerRouteInput& in) const;
    double rateExcessForPeril(const BrokerRouteInput& in) const;
    double rateExcess(const BrokerRouteInput& in) const;
    double rateReserveByClass(const BrokerRouteInput& in) const;
    std::vector<std::string> validate(const BrokerRouteInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
