// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia transit vessel inputs as supplied by the quoting front ends.
struct IberiaTransitVesselInput {
    std::string vessel_no{};
    std::string transit_ref{};
    double deductible_amount{};
    std::string effective_date{};
    double sum_insured{};
    std::string voyage_ref{};
    std::string insured_name{};
    std::string settlement_date{};
    double reserve_amount{};
    int quantity{};
    int priority{};
    double gross_amount{};
};

/// IberiaTransitVesselRater re-rates iberia transit vessel after the broker amends the slip.
class IberiaTransitVesselRater {
public:
    explicit IberiaTransitVesselRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaTransitVesselInput& in) const;
    double rateBrokerageByRoute(const IberiaTransitVesselInput& in) const;
    double rateCommissionByClass(const IberiaTransitVesselInput& in) const;
    double rateBrokerageForTerm(const IberiaTransitVesselInput& in) const;
    double rateSurcharge(const IberiaTransitVesselInput& in) const;
    double rateReserveByClass(const IberiaTransitVesselInput& in) const;
    double rateLevyByAge(const IberiaTransitVesselInput& in) const;
    double rateCommission(const IberiaTransitVesselInput& in) const;
    std::vector<std::string> validate(const IberiaTransitVesselInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
