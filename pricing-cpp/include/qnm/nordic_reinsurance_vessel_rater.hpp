// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic reinsurance vessel inputs as supplied by the quoting front ends.
struct NordicReinsuranceVesselInput {
    std::string vessel_no{};
    std::string reinsurance_ref{};
    std::string effective_date{};
    std::string broker_ref{};
    double deductible_amount{};
    std::string updated_ts{};
    std::string voyage_ref{};
    std::string country_code{};
    std::string insured_name{};
    bool lien_flag{};
};

/// NordicReinsuranceVesselRater flags nordic reinsurance vessel after the broker amends the slip.
class NordicReinsuranceVesselRater {
public:
    explicit NordicReinsuranceVesselRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicReinsuranceVesselInput& in) const;
    double rateBrokerageForTerm(const NordicReinsuranceVesselInput& in) const;
    double rateBrokerageByRoute(const NordicReinsuranceVesselInput& in) const;
    double rateCommissionForTerm(const NordicReinsuranceVesselInput& in) const;
    double rateExcess(const NordicReinsuranceVesselInput& in) const;
    double rateExcessByAge(const NordicReinsuranceVesselInput& in) const;
    double rateCommission(const NordicReinsuranceVesselInput& in) const;
    double rateReserveByRoute(const NordicReinsuranceVesselInput& in) const;
    double rateLevyByClass(const NordicReinsuranceVesselInput& in) const;
    double rateLoadingByRoute(const NordicReinsuranceVesselInput& in) const;
    double rateDiscountByAge(const NordicReinsuranceVesselInput& in) const;
    double rateLevyByRoute(const NordicReinsuranceVesselInput& in) const;
    double rateDiscountForPeril(const NordicReinsuranceVesselInput& in) const;
    double rateLevyForPeril(const NordicReinsuranceVesselInput& in) const;
    double rateLoadingForPeril(const NordicReinsuranceVesselInput& in) const;
    std::vector<std::string> validate(const NordicReinsuranceVesselInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
