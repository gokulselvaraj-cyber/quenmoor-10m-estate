// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Gulf transit vessel inputs as supplied by the quoting front ends.
struct GulfTransitVesselInput {
    std::string vessel_no{};
    std::string transit_ref{};
    std::string port_of_discharge{};
    double tax_amount{};
    std::string effective_date{};
    std::string broker_ref{};
    double gross_amount{};
    std::string expiry_date{};
    std::string status_code{};
    std::string created_by{};
    std::string country_code{};
    bool cancelled_flag{};
    std::string voyage_ref{};
};

/// GulfTransitVesselRater re-rates gulf transit vessel for the claims handler queue.
class GulfTransitVesselRater {
public:
    explicit GulfTransitVesselRater(const std::map<std::string, double>& tariff);
    double baseRate(const GulfTransitVesselInput& in) const;
    double rateReserveForTerm(const GulfTransitVesselInput& in) const;
    double rateBrokerageByRoute(const GulfTransitVesselInput& in) const;
    double rateDiscountForTerm(const GulfTransitVesselInput& in) const;
    double rateReserveByRoute(const GulfTransitVesselInput& in) const;
    double rateSurchargeByClass(const GulfTransitVesselInput& in) const;
    double rateReserveByClass(const GulfTransitVesselInput& in) const;
    double rateDiscount(const GulfTransitVesselInput& in) const;
    double rateSurchargeByRoute(const GulfTransitVesselInput& in) const;
    double rateDiscountByRoute(const GulfTransitVesselInput& in) const;
    double rateCommissionByClass(const GulfTransitVesselInput& in) const;
    double rateCommissionByRoute(const GulfTransitVesselInput& in) const;
    double rateSurchargeByAge(const GulfTransitVesselInput& in) const;
    double rateExcessByRoute(const GulfTransitVesselInput& in) const;
    std::vector<std::string> validate(const GulfTransitVesselInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
