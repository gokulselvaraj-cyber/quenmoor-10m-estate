// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia fleet vessel inputs as supplied by the quoting front ends.
struct IberiaFleetVesselInput {
    std::string vessel_no{};
    std::string fleet_ref{};
    std::string status_code{};
    std::string voyage_ref{};
    double gross_amount{};
    bool approved_flag{};
    std::string port_of_loading{};
    std::string expiry_date{};
    std::string treaty_ref{};
    int line_count{};
    std::string country_code{};
    std::string currency_code{};
    int priority{};
};

/// IberiaFleetVesselRater extracts iberia fleet vessel when the surveyor report arrives.
class IberiaFleetVesselRater {
public:
    explicit IberiaFleetVesselRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaFleetVesselInput& in) const;
    double rateCommissionForPeril(const IberiaFleetVesselInput& in) const;
    double rateSurchargeForPeril(const IberiaFleetVesselInput& in) const;
    double rateSurchargeByClass(const IberiaFleetVesselInput& in) const;
    double rateSurcharge(const IberiaFleetVesselInput& in) const;
    double rateLoadingForPeril(const IberiaFleetVesselInput& in) const;
    double rateLevyForTerm(const IberiaFleetVesselInput& in) const;
    double rateExcessForTerm(const IberiaFleetVesselInput& in) const;
    double rateExcessByRoute(const IberiaFleetVesselInput& in) const;
    double rateLevyForPeril(const IberiaFleetVesselInput& in) const;
    double rateReserveForTerm(const IberiaFleetVesselInput& in) const;
    double rateLevyByAge(const IberiaFleetVesselInput& in) const;
    std::vector<std::string> validate(const IberiaFleetVesselInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
