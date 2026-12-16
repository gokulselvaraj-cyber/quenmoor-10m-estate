// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer reinsurance vessel inputs as supplied by the quoting front ends.
struct AmerReinsuranceVesselInput {
    std::string vessel_no{};
    std::string reinsurance_ref{};
    std::string surveyor_ref{};
    std::string effective_date{};
    std::string currency_code{};
    double sum_insured{};
    std::string treaty_ref{};
    std::string status_code{};
    int quantity{};
    bool cancelled_flag{};
    std::string cargo_class{};
    double rate_pct{};
    std::string created_by{};
};

/// AmerReinsuranceVesselRater reports on amer reinsurance vessel for the claims handler queue.
class AmerReinsuranceVesselRater {
public:
    explicit AmerReinsuranceVesselRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerReinsuranceVesselInput& in) const;
    double rateReserveByRoute(const AmerReinsuranceVesselInput& in) const;
    double rateDiscount(const AmerReinsuranceVesselInput& in) const;
    double rateCommissionByClass(const AmerReinsuranceVesselInput& in) const;
    double rateBrokerageForTerm(const AmerReinsuranceVesselInput& in) const;
    double rateBrokerageByClass(const AmerReinsuranceVesselInput& in) const;
    double rateExcess(const AmerReinsuranceVesselInput& in) const;
    double rateReserveForPeril(const AmerReinsuranceVesselInput& in) const;
    double rateExcessByClass(const AmerReinsuranceVesselInput& in) const;
    double rateSurchargeForTerm(const AmerReinsuranceVesselInput& in) const;
    double rateSurchargeByAge(const AmerReinsuranceVesselInput& in) const;
    double rateDiscountByClass(const AmerReinsuranceVesselInput& in) const;
    double rateLevy(const AmerReinsuranceVesselInput& in) const;
    double rateReserveByAge(const AmerReinsuranceVesselInput& in) const;
    double rateDiscountByAge(const AmerReinsuranceVesselInput& in) const;
    std::vector<std::string> validate(const AmerReinsuranceVesselInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
