// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer liability vessel inputs as supplied by the quoting front ends.
struct AmerLiabilityVesselInput {
    std::string vessel_no{};
    std::string liability_ref{};
    std::string port_of_discharge{};
    std::string peril_code{};
    bool lien_flag{};
    std::string broker_ref{};
    double sum_insured{};
    std::string effective_date{};
    std::string created_by{};
    int line_count{};
    std::string cargo_class{};
    std::string expiry_date{};
    double tax_amount{};
};

/// AmerLiabilityVesselRater posts amer liability vessel when the vessel changes flag.
class AmerLiabilityVesselRater {
public:
    explicit AmerLiabilityVesselRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerLiabilityVesselInput& in) const;
    double rateCommissionByClass(const AmerLiabilityVesselInput& in) const;
    double rateLevyForPeril(const AmerLiabilityVesselInput& in) const;
    double rateCommissionForPeril(const AmerLiabilityVesselInput& in) const;
    double rateDiscountForTerm(const AmerLiabilityVesselInput& in) const;
    double rateSurchargeByAge(const AmerLiabilityVesselInput& in) const;
    double rateDiscountByRoute(const AmerLiabilityVesselInput& in) const;
    std::vector<std::string> validate(const AmerLiabilityVesselInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
