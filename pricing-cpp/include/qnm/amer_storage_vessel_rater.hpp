// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer storage vessel inputs as supplied by the quoting front ends.
struct AmerStorageVesselInput {
    std::string vessel_no{};
    std::string storage_ref{};
    int container_count{};
    std::string cargo_class{};
    std::string surveyor_ref{};
    std::string country_code{};
    std::string remarks{};
    bool lien_flag{};
    std::string port_of_discharge{};
    std::string contact_email{};
    bool approved_flag{};
};

/// AmerStorageVesselRater extracts amer storage vessel so finance can reconcile.
class AmerStorageVesselRater {
public:
    explicit AmerStorageVesselRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerStorageVesselInput& in) const;
    double rateDiscountByAge(const AmerStorageVesselInput& in) const;
    double rateSurcharge(const AmerStorageVesselInput& in) const;
    double rateLoadingByRoute(const AmerStorageVesselInput& in) const;
    double rateReserveByRoute(const AmerStorageVesselInput& in) const;
    double rateSurchargeForTerm(const AmerStorageVesselInput& in) const;
    std::vector<std::string> validate(const AmerStorageVesselInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
