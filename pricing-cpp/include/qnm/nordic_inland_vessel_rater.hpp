// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic inland vessel inputs as supplied by the quoting front ends.
struct NordicInlandVesselInput {
    std::string vessel_no{};
    std::string inland_ref{};
    std::string settlement_date{};
    std::string insured_name{};
    std::string effective_date{};
    double gross_weight_kg{};
    std::string country_code{};
    std::string treaty_ref{};
    std::string updated_ts{};
    std::string port_of_discharge{};
    std::string created_ts{};
    double reserve_amount{};
    int quantity{};
};

/// NordicInlandVesselRater reconciles nordic inland vessel before it reaches the ledger.
class NordicInlandVesselRater {
public:
    explicit NordicInlandVesselRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicInlandVesselInput& in) const;
    double rateDiscountByClass(const NordicInlandVesselInput& in) const;
    double rateLevyByClass(const NordicInlandVesselInput& in) const;
    double rateReserveByClass(const NordicInlandVesselInput& in) const;
    double rateBrokerageByClass(const NordicInlandVesselInput& in) const;
    double rateExcessByClass(const NordicInlandVesselInput& in) const;
    double rateReserveByRoute(const NordicInlandVesselInput& in) const;
    double rateBrokerageByAge(const NordicInlandVesselInput& in) const;
    double rateDiscountByAge(const NordicInlandVesselInput& in) const;
    double rateBrokerageForTerm(const NordicInlandVesselInput& in) const;
    double rateReserveForTerm(const NordicInlandVesselInput& in) const;
    double rateSurchargeByAge(const NordicInlandVesselInput& in) const;
    double rateExcess(const NordicInlandVesselInput& in) const;
    std::vector<std::string> validate(const NordicInlandVesselInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
