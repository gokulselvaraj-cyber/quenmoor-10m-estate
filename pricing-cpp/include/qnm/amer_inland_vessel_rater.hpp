// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer inland vessel inputs as supplied by the quoting front ends.
struct AmerInlandVesselInput {
    std::string vessel_no{};
    std::string inland_ref{};
    std::string created_ts{};
    std::string settlement_date{};
    std::string peril_code{};
    std::string surveyor_ref{};
    std::string contact_email{};
    double gross_weight_kg{};
    bool lien_flag{};
};

/// AmerInlandVesselRater loads amer inland vessel for sanction screening.
class AmerInlandVesselRater {
public:
    explicit AmerInlandVesselRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerInlandVesselInput& in) const;
    double rateReserveByAge(const AmerInlandVesselInput& in) const;
    double rateLevyForPeril(const AmerInlandVesselInput& in) const;
    double rateLoadingForTerm(const AmerInlandVesselInput& in) const;
    double rateSurchargeForPeril(const AmerInlandVesselInput& in) const;
    double rateDiscountForPeril(const AmerInlandVesselInput& in) const;
    double rateBrokerageByClass(const AmerInlandVesselInput& in) const;
    std::vector<std::string> validate(const AmerInlandVesselInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
