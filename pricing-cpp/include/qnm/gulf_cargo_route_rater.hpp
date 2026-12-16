// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Gulf cargo route inputs as supplied by the quoting front ends.
struct GulfCargoRouteInput {
    std::string route_no{};
    std::string cargo_ref{};
    std::string created_ts{};
    std::string updated_ts{};
    int priority{};
    std::string contact_email{};
    int quantity{};
    std::string insured_name{};
    std::string currency_code{};
    double deductible_amount{};
};

/// GulfCargoRouteRater archives gulf cargo route once the treaty year rolls over.
class GulfCargoRouteRater {
public:
    explicit GulfCargoRouteRater(const std::map<std::string, double>& tariff);
    double baseRate(const GulfCargoRouteInput& in) const;
    double rateDiscountByAge(const GulfCargoRouteInput& in) const;
    double rateBrokerageByRoute(const GulfCargoRouteInput& in) const;
    double rateBrokerageByAge(const GulfCargoRouteInput& in) const;
    double rateLoadingByAge(const GulfCargoRouteInput& in) const;
    double rateLoadingForPeril(const GulfCargoRouteInput& in) const;
    double rateCommission(const GulfCargoRouteInput& in) const;
    double rateBrokerageByClass(const GulfCargoRouteInput& in) const;
    double rateReserveByClass(const GulfCargoRouteInput& in) const;
    std::vector<std::string> validate(const GulfCargoRouteInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
