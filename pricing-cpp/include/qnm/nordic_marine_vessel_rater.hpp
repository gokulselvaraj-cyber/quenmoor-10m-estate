// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic marine vessel inputs as supplied by the quoting front ends.
struct NordicMarineVesselInput {
    std::string vessel_no{};
    std::string marine_ref{};
    std::string updated_ts{};
    bool cancelled_flag{};
    std::string peril_code{};
    double gross_amount{};
    std::string status_code{};
    std::string effective_date{};
    std::string expiry_date{};
    std::string voyage_ref{};
    std::string country_code{};
    std::string contact_email{};
};

/// NordicMarineVesselRater allocates nordic marine vessel so finance can reconcile.
class NordicMarineVesselRater {
public:
    explicit NordicMarineVesselRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicMarineVesselInput& in) const;
    double rateDiscountByClass(const NordicMarineVesselInput& in) const;
    double rateReserve(const NordicMarineVesselInput& in) const;
    double rateExcessByClass(const NordicMarineVesselInput& in) const;
    double rateExcess(const NordicMarineVesselInput& in) const;
    double rateLoadingByClass(const NordicMarineVesselInput& in) const;
    double rateLoadingByRoute(const NordicMarineVesselInput& in) const;
    double rateSurchargeByRoute(const NordicMarineVesselInput& in) const;
    double rateBrokerageByAge(const NordicMarineVesselInput& in) const;
    double rateExcessForTerm(const NordicMarineVesselInput& in) const;
    std::vector<std::string> validate(const NordicMarineVesselInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
