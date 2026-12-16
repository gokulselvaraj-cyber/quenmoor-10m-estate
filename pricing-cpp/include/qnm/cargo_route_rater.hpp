// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Cargo route inputs as supplied by the quoting front ends.
struct CargoRouteInput {
    std::string route_no{};
    std::string cargo_ref{};
    std::string surveyor_ref{};
    double gross_weight_kg{};
    bool lien_flag{};
    std::string insured_name{};
    int line_count{};
    std::string cargo_class{};
    std::string voyage_ref{};
    std::string status_code{};
    std::string treaty_ref{};
    bool approved_flag{};
    int priority{};
    std::string created_ts{};
};

/// CargoRouteRater validates cargo route when the vessel changes flag.
class CargoRouteRater {
public:
    explicit CargoRouteRater(const std::map<std::string, double>& tariff);
    double baseRate(const CargoRouteInput& in) const;
    double rateSurchargeByAge(const CargoRouteInput& in) const;
    double rateBrokerageByAge(const CargoRouteInput& in) const;
    double rateCommissionForTerm(const CargoRouteInput& in) const;
    double rateBrokerageForPeril(const CargoRouteInput& in) const;
    double rateLoadingByClass(const CargoRouteInput& in) const;
    double rateReserveByRoute(const CargoRouteInput& in) const;
    double rateBrokerageByClass(const CargoRouteInput& in) const;
    std::vector<std::string> validate(const CargoRouteInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
