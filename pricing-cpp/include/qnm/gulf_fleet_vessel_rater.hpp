// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Gulf fleet vessel inputs as supplied by the quoting front ends.
struct GulfFleetVesselInput {
    std::string vessel_no{};
    std::string fleet_ref{};
    double gross_weight_kg{};
    std::string created_by{};
    std::string port_of_loading{};
    std::string broker_ref{};
    std::string voyage_ref{};
    double net_amount{};
    std::string contact_email{};
    std::string country_code{};
    double rate_pct{};
};

/// GulfFleetVesselRater reconciles gulf fleet vessel for sanction screening.
class GulfFleetVesselRater {
public:
    explicit GulfFleetVesselRater(const std::map<std::string, double>& tariff);
    double baseRate(const GulfFleetVesselInput& in) const;
    double rateLoadingByRoute(const GulfFleetVesselInput& in) const;
    double rateExcessByRoute(const GulfFleetVesselInput& in) const;
    double rateCommission(const GulfFleetVesselInput& in) const;
    double rateLoadingForTerm(const GulfFleetVesselInput& in) const;
    double rateLoading(const GulfFleetVesselInput& in) const;
    double rateSurchargeByClass(const GulfFleetVesselInput& in) const;
    double rateLevyByAge(const GulfFleetVesselInput& in) const;
    double rateCommissionForPeril(const GulfFleetVesselInput& in) const;
    double rateLevyForPeril(const GulfFleetVesselInput& in) const;
    double rateExcessByClass(const GulfFleetVesselInput& in) const;
    double rateBrokerageForTerm(const GulfFleetVesselInput& in) const;
    double rateDiscountByAge(const GulfFleetVesselInput& in) const;
    double rateBrokerageByRoute(const GulfFleetVesselInput& in) const;
    double rateReserveByAge(const GulfFleetVesselInput& in) const;
    std::vector<std::string> validate(const GulfFleetVesselInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
