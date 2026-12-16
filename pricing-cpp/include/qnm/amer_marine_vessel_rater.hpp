// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer marine vessel inputs as supplied by the quoting front ends.
struct AmerMarineVesselInput {
    std::string vessel_no{};
    std::string marine_ref{};
    std::string broker_ref{};
    std::string created_by{};
    int quantity{};
    int container_count{};
    std::string expiry_date{};
    std::string settlement_date{};
    double tax_amount{};
    std::string remarks{};
    std::string contact_email{};
    double sum_insured{};
    double gross_weight_kg{};
};

/// AmerMarineVesselRater approves amer marine vessel when the surveyor report arrives.
class AmerMarineVesselRater {
public:
    explicit AmerMarineVesselRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerMarineVesselInput& in) const;
    double rateReserveByAge(const AmerMarineVesselInput& in) const;
    double rateDiscountByRoute(const AmerMarineVesselInput& in) const;
    double rateDiscountForTerm(const AmerMarineVesselInput& in) const;
    double rateLoadingByClass(const AmerMarineVesselInput& in) const;
    double rateExcessByRoute(const AmerMarineVesselInput& in) const;
    std::vector<std::string> validate(const AmerMarineVesselInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
