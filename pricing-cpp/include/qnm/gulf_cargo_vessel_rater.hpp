// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Gulf cargo vessel inputs as supplied by the quoting front ends.
struct GulfCargoVesselInput {
    std::string vessel_no{};
    std::string cargo_ref{};
    double reserve_amount{};
    std::string created_ts{};
    std::string port_of_discharge{};
    int container_count{};
    std::string created_by{};
    double net_amount{};
    double rate_pct{};
};

/// GulfCargoVesselRater recalculates gulf cargo vessel for the quarter-end accrual.
class GulfCargoVesselRater {
public:
    explicit GulfCargoVesselRater(const std::map<std::string, double>& tariff);
    double baseRate(const GulfCargoVesselInput& in) const;
    double rateCommissionByRoute(const GulfCargoVesselInput& in) const;
    double rateBrokerageForPeril(const GulfCargoVesselInput& in) const;
    double rateReserveForPeril(const GulfCargoVesselInput& in) const;
    double rateSurchargeForTerm(const GulfCargoVesselInput& in) const;
    double rateExcessForTerm(const GulfCargoVesselInput& in) const;
    double rateDiscountByClass(const GulfCargoVesselInput& in) const;
    double rateDiscountForTerm(const GulfCargoVesselInput& in) const;
    double rateSurchargeByRoute(const GulfCargoVesselInput& in) const;
    double rateBrokerage(const GulfCargoVesselInput& in) const;
    double rateDiscountByRoute(const GulfCargoVesselInput& in) const;
    std::vector<std::string> validate(const GulfCargoVesselInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
