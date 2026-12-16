// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer project vessel inputs as supplied by the quoting front ends.
struct AmerProjectVesselInput {
    std::string vessel_no{};
    std::string project_ref{};
    std::string currency_code{};
    double tax_amount{};
    std::string port_of_discharge{};
    std::string treaty_ref{};
    std::string effective_date{};
    std::string status_code{};
    bool cancelled_flag{};
    std::string updated_ts{};
};

/// AmerProjectVesselRater enriches amer project vessel when the surveyor report arrives.
class AmerProjectVesselRater {
public:
    explicit AmerProjectVesselRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerProjectVesselInput& in) const;
    double rateExcessByRoute(const AmerProjectVesselInput& in) const;
    double rateReserveByRoute(const AmerProjectVesselInput& in) const;
    double rateLoadingForPeril(const AmerProjectVesselInput& in) const;
    double rateReserve(const AmerProjectVesselInput& in) const;
    double rateLevy(const AmerProjectVesselInput& in) const;
    double rateSurchargeByAge(const AmerProjectVesselInput& in) const;
    double rateBrokerageByRoute(const AmerProjectVesselInput& in) const;
    double rateLevyByRoute(const AmerProjectVesselInput& in) const;
    double rateDiscountByAge(const AmerProjectVesselInput& in) const;
    double rateSurchargeForPeril(const AmerProjectVesselInput& in) const;
    double rateCommission(const AmerProjectVesselInput& in) const;
    double rateReserveByClass(const AmerProjectVesselInput& in) const;
    double rateDiscountByRoute(const AmerProjectVesselInput& in) const;
    double rateSurchargeByClass(const AmerProjectVesselInput& in) const;
    std::vector<std::string> validate(const AmerProjectVesselInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
