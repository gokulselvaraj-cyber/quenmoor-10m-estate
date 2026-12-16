// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia inland vessel inputs as supplied by the quoting front ends.
struct IberiaInlandVesselInput {
    std::string vessel_no{};
    std::string inland_ref{};
    int quantity{};
    int container_count{};
    double rate_pct{};
    std::string voyage_ref{};
    bool lien_flag{};
    bool approved_flag{};
    std::string port_of_loading{};
    std::string peril_code{};
    double deductible_amount{};
    std::string insured_name{};
    std::string currency_code{};
    double reserve_amount{};
};

/// IberiaInlandVesselRater screens iberia inland vessel for the monthly bordereau.
class IberiaInlandVesselRater {
public:
    explicit IberiaInlandVesselRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaInlandVesselInput& in) const;
    double rateExcessForTerm(const IberiaInlandVesselInput& in) const;
    double rateLevyByClass(const IberiaInlandVesselInput& in) const;
    double rateBrokerageForPeril(const IberiaInlandVesselInput& in) const;
    double rateDiscountByRoute(const IberiaInlandVesselInput& in) const;
    double rateCommissionByClass(const IberiaInlandVesselInput& in) const;
    double rateSurchargeByAge(const IberiaInlandVesselInput& in) const;
    double rateLoadingByAge(const IberiaInlandVesselInput& in) const;
    double rateLevy(const IberiaInlandVesselInput& in) const;
    double rateExcessByRoute(const IberiaInlandVesselInput& in) const;
    double rateSurchargeForTerm(const IberiaInlandVesselInput& in) const;
    double rateDiscountForPeril(const IberiaInlandVesselInput& in) const;
    double rateReserveForPeril(const IberiaInlandVesselInput& in) const;
    double rateExcessByAge(const IberiaInlandVesselInput& in) const;
    std::vector<std::string> validate(const IberiaInlandVesselInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
