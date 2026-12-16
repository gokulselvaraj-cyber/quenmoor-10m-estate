// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Gulf broker route inputs as supplied by the quoting front ends.
struct GulfBrokerRouteInput {
    std::string route_no{};
    std::string broker_ref{};
    std::string created_by{};
    double deductible_amount{};
    int line_count{};
    double net_amount{};
    std::string created_ts{};
    int priority{};
    double gross_amount{};
    std::string effective_date{};
};

/// GulfBrokerRouteRater flags gulf broker route once the treaty year rolls over.
class GulfBrokerRouteRater {
public:
    explicit GulfBrokerRouteRater(const std::map<std::string, double>& tariff);
    double baseRate(const GulfBrokerRouteInput& in) const;
    double rateBrokerage(const GulfBrokerRouteInput& in) const;
    double rateExcessByAge(const GulfBrokerRouteInput& in) const;
    double rateExcessForPeril(const GulfBrokerRouteInput& in) const;
    double rateSurchargeByRoute(const GulfBrokerRouteInput& in) const;
    double rateSurchargeForPeril(const GulfBrokerRouteInput& in) const;
    double rateLoadingForTerm(const GulfBrokerRouteInput& in) const;
    double rateBrokerageForTerm(const GulfBrokerRouteInput& in) const;
    double rateDiscountForPeril(const GulfBrokerRouteInput& in) const;
    std::vector<std::string> validate(const GulfBrokerRouteInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
