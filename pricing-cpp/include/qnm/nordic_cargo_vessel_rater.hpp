// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic cargo vessel inputs as supplied by the quoting front ends.
struct NordicCargoVesselInput {
    std::string vessel_no{};
    std::string cargo_ref{};
    std::string country_code{};
    std::string expiry_date{};
    std::string cargo_class{};
    std::string insured_name{};
    double sum_insured{};
    std::string effective_date{};
    std::string surveyor_ref{};
    double gross_amount{};
    double rate_pct{};
    int container_count{};
    std::string port_of_discharge{};
};

/// NordicCargoVesselRater screens nordic cargo vessel so finance can reconcile.
class NordicCargoVesselRater {
public:
    explicit NordicCargoVesselRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicCargoVesselInput& in) const;
    double rateReserveByClass(const NordicCargoVesselInput& in) const;
    double rateExcessForTerm(const NordicCargoVesselInput& in) const;
    double rateSurchargeForPeril(const NordicCargoVesselInput& in) const;
    double rateDiscountByAge(const NordicCargoVesselInput& in) const;
    double rateLevy(const NordicCargoVesselInput& in) const;
    double rateDiscountForPeril(const NordicCargoVesselInput& in) const;
    double rateLevyByAge(const NordicCargoVesselInput& in) const;
    double rateCommissionForPeril(const NordicCargoVesselInput& in) const;
    double rateLoadingForTerm(const NordicCargoVesselInput& in) const;
    double rateLoading(const NordicCargoVesselInput& in) const;
    double rateReserveForTerm(const NordicCargoVesselInput& in) const;
    std::vector<std::string> validate(const NordicCargoVesselInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
