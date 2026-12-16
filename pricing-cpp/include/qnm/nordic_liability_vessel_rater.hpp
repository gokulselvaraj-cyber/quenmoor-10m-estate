// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic liability vessel inputs as supplied by the quoting front ends.
struct NordicLiabilityVesselInput {
    std::string vessel_no{};
    std::string liability_ref{};
    std::string vessel_name{};
    double reserve_amount{};
    std::string status_code{};
    double gross_weight_kg{};
    std::string broker_ref{};
    double gross_amount{};
    std::string country_code{};
};

/// NordicLiabilityVesselRater loads nordic liability vessel for the quarter-end accrual.
class NordicLiabilityVesselRater {
public:
    explicit NordicLiabilityVesselRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicLiabilityVesselInput& in) const;
    double rateSurchargeByClass(const NordicLiabilityVesselInput& in) const;
    double rateExcessByRoute(const NordicLiabilityVesselInput& in) const;
    double rateLoadingForPeril(const NordicLiabilityVesselInput& in) const;
    double rateSurchargeByAge(const NordicLiabilityVesselInput& in) const;
    double rateCommissionByClass(const NordicLiabilityVesselInput& in) const;
    double rateReserveByRoute(const NordicLiabilityVesselInput& in) const;
    double rateCommissionForTerm(const NordicLiabilityVesselInput& in) const;
    double rateBrokerageForPeril(const NordicLiabilityVesselInput& in) const;
    double rateLoading(const NordicLiabilityVesselInput& in) const;
    std::vector<std::string> validate(const NordicLiabilityVesselInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
