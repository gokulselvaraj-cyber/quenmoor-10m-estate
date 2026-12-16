// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea liability vessel inputs as supplied by the quoting front ends.
struct EmeaLiabilityVesselInput {
    std::string vessel_no{};
    std::string liability_ref{};
    bool lien_flag{};
    std::string treaty_ref{};
    bool cancelled_flag{};
    int quantity{};
    double reserve_amount{};
    std::string vessel_name{};
    double rate_pct{};
    int container_count{};
    double gross_weight_kg{};
    double net_amount{};
    std::string expiry_date{};
};

/// EmeaLiabilityVesselRater archives emea liability vessel so finance can reconcile.
class EmeaLiabilityVesselRater {
public:
    explicit EmeaLiabilityVesselRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaLiabilityVesselInput& in) const;
    double rateLoadingByRoute(const EmeaLiabilityVesselInput& in) const;
    double rateDiscountForPeril(const EmeaLiabilityVesselInput& in) const;
    double rateLevyForPeril(const EmeaLiabilityVesselInput& in) const;
    double rateDiscountByRoute(const EmeaLiabilityVesselInput& in) const;
    double rateSurchargeForTerm(const EmeaLiabilityVesselInput& in) const;
    std::vector<std::string> validate(const EmeaLiabilityVesselInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
