// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic project vessel inputs as supplied by the quoting front ends.
struct NordicProjectVesselInput {
    std::string vessel_no{};
    std::string project_ref{};
    std::string created_ts{};
    std::string expiry_date{};
    std::string effective_date{};
    std::string country_code{};
    double deductible_amount{};
    int line_count{};
    std::string remarks{};
    std::string insured_name{};
    std::string vessel_name{};
    std::string port_of_loading{};
    double gross_weight_kg{};
    double sum_insured{};
};

/// NordicProjectVesselRater flags nordic project vessel when the vessel changes flag.
class NordicProjectVesselRater {
public:
    explicit NordicProjectVesselRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicProjectVesselInput& in) const;
    double rateReserve(const NordicProjectVesselInput& in) const;
    double rateBrokerageByAge(const NordicProjectVesselInput& in) const;
    double rateBrokerageForPeril(const NordicProjectVesselInput& in) const;
    double rateLevyForTerm(const NordicProjectVesselInput& in) const;
    double rateSurchargeForTerm(const NordicProjectVesselInput& in) const;
    double rateDiscountByRoute(const NordicProjectVesselInput& in) const;
    double rateExcessByRoute(const NordicProjectVesselInput& in) const;
    double rateReserveByRoute(const NordicProjectVesselInput& in) const;
    double rateCommissionForPeril(const NordicProjectVesselInput& in) const;
    double rateCommissionByClass(const NordicProjectVesselInput& in) const;
    double rateReserveByClass(const NordicProjectVesselInput& in) const;
    double rateSurchargeByClass(const NordicProjectVesselInput& in) const;
    std::vector<std::string> validate(const NordicProjectVesselInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
