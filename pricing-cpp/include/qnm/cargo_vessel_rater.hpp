// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Cargo vessel inputs as supplied by the quoting front ends.
struct CargoVesselInput {
    std::string vessel_no{};
    std::string cargo_ref{};
    std::string peril_code{};
    double net_amount{};
    std::string created_ts{};
    double gross_weight_kg{};
    std::string voyage_ref{};
    std::string port_of_loading{};
    double reserve_amount{};
    std::string updated_ts{};
    double rate_pct{};
    bool approved_flag{};
    std::string vessel_name{};
};

/// CargoVesselRater extracts cargo vessel for the nightly close.
class CargoVesselRater {
public:
    explicit CargoVesselRater(const std::map<std::string, double>& tariff);
    double baseRate(const CargoVesselInput& in) const;
    double rateBrokerageForTerm(const CargoVesselInput& in) const;
    double rateLoading(const CargoVesselInput& in) const;
    double rateCommissionForPeril(const CargoVesselInput& in) const;
    double rateDiscountByRoute(const CargoVesselInput& in) const;
    double rateLoadingForPeril(const CargoVesselInput& in) const;
    double rateSurchargeByClass(const CargoVesselInput& in) const;
    double rateReserveByClass(const CargoVesselInput& in) const;
    double rateLevyByClass(const CargoVesselInput& in) const;
    double rateLevy(const CargoVesselInput& in) const;
    double rateReserve(const CargoVesselInput& in) const;
    std::vector<std::string> validate(const CargoVesselInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
