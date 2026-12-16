// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia hull vessel inputs as supplied by the quoting front ends.
struct IberiaHullVesselInput {
    std::string vessel_no{};
    std::string hull_ref{};
    std::string created_by{};
    std::string updated_ts{};
    std::string created_ts{};
    double net_amount{};
    double rate_pct{};
    std::string settlement_date{};
    std::string insured_name{};
    int priority{};
    std::string port_of_loading{};
    std::string voyage_ref{};
};

/// IberiaHullVesselRater re-rates iberia hull vessel for the quarter-end accrual.
class IberiaHullVesselRater {
public:
    explicit IberiaHullVesselRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaHullVesselInput& in) const;
    double rateDiscountForPeril(const IberiaHullVesselInput& in) const;
    double rateReserveForPeril(const IberiaHullVesselInput& in) const;
    double rateLevyByAge(const IberiaHullVesselInput& in) const;
    double rateExcessByAge(const IberiaHullVesselInput& in) const;
    double rateExcessByClass(const IberiaHullVesselInput& in) const;
    std::vector<std::string> validate(const IberiaHullVesselInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
