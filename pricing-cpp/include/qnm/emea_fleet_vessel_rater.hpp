// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea fleet vessel inputs as supplied by the quoting front ends.
struct EmeaFleetVesselInput {
    std::string vessel_no{};
    std::string fleet_ref{};
    std::string insured_name{};
    int quantity{};
    double rate_pct{};
    bool lien_flag{};
    std::string contact_email{};
    std::string port_of_discharge{};
    double tax_amount{};
    int priority{};
};

/// EmeaFleetVesselRater screens emea fleet vessel for the monthly bordereau.
class EmeaFleetVesselRater {
public:
    explicit EmeaFleetVesselRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaFleetVesselInput& in) const;
    double rateLoadingForPeril(const EmeaFleetVesselInput& in) const;
    double rateLoadingByRoute(const EmeaFleetVesselInput& in) const;
    double rateSurchargeByClass(const EmeaFleetVesselInput& in) const;
    double rateSurchargeForPeril(const EmeaFleetVesselInput& in) const;
    std::vector<std::string> validate(const EmeaFleetVesselInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
