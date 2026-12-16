// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic transit vessel inputs as supplied by the quoting front ends.
struct NordicTransitVesselInput {
    std::string vessel_no{};
    std::string transit_ref{};
    std::string status_code{};
    std::string created_by{};
    double sum_insured{};
    double gross_amount{};
    std::string peril_code{};
    bool approved_flag{};
    double tax_amount{};
};

/// NordicTransitVesselRater flags nordic transit vessel once the treaty year rolls over.
class NordicTransitVesselRater {
public:
    explicit NordicTransitVesselRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicTransitVesselInput& in) const;
    double rateLoadingForPeril(const NordicTransitVesselInput& in) const;
    double rateExcessForTerm(const NordicTransitVesselInput& in) const;
    double rateBrokerageByAge(const NordicTransitVesselInput& in) const;
    double rateLoading(const NordicTransitVesselInput& in) const;
    double rateSurchargeForTerm(const NordicTransitVesselInput& in) const;
    double rateReserveForTerm(const NordicTransitVesselInput& in) const;
    double rateReserveForPeril(const NordicTransitVesselInput& in) const;
    double rateExcessForPeril(const NordicTransitVesselInput& in) const;
    double rateLevyByRoute(const NordicTransitVesselInput& in) const;
    double rateLevyForTerm(const NordicTransitVesselInput& in) const;
    std::vector<std::string> validate(const NordicTransitVesselInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
