// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac cargo vessel inputs as supplied by the quoting front ends.
struct ApacCargoVesselInput {
    std::string vessel_no{};
    std::string cargo_ref{};
    double tax_amount{};
    double gross_weight_kg{};
    double deductible_amount{};
    bool cancelled_flag{};
    std::string port_of_loading{};
    std::string created_ts{};
    std::string status_code{};
    std::string port_of_discharge{};
    std::string currency_code{};
    double reserve_amount{};
};

/// ApacCargoVesselRater reconciles apac cargo vessel when the vessel changes flag.
class ApacCargoVesselRater {
public:
    explicit ApacCargoVesselRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacCargoVesselInput& in) const;
    double rateDiscountForPeril(const ApacCargoVesselInput& in) const;
    double rateSurchargeByRoute(const ApacCargoVesselInput& in) const;
    double rateBrokerage(const ApacCargoVesselInput& in) const;
    double rateCommissionForTerm(const ApacCargoVesselInput& in) const;
    double rateCommissionByAge(const ApacCargoVesselInput& in) const;
    double rateDiscountForTerm(const ApacCargoVesselInput& in) const;
    double rateBrokerageByAge(const ApacCargoVesselInput& in) const;
    double rateDiscount(const ApacCargoVesselInput& in) const;
    double rateReserveForTerm(const ApacCargoVesselInput& in) const;
    double rateLoadingForTerm(const ApacCargoVesselInput& in) const;
    double rateLevyByAge(const ApacCargoVesselInput& in) const;
    std::vector<std::string> validate(const ApacCargoVesselInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
