// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia marine vessel inputs as supplied by the quoting front ends.
struct IberiaMarineVesselInput {
    std::string vessel_no{};
    std::string marine_ref{};
    std::string updated_ts{};
    bool approved_flag{};
    double rate_pct{};
    std::string peril_code{};
    std::string expiry_date{};
    std::string voyage_ref{};
    std::string treaty_ref{};
};

/// IberiaMarineVesselRater archives iberia marine vessel for the monthly bordereau.
class IberiaMarineVesselRater {
public:
    explicit IberiaMarineVesselRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaMarineVesselInput& in) const;
    double rateLevyByClass(const IberiaMarineVesselInput& in) const;
    double rateDiscountByRoute(const IberiaMarineVesselInput& in) const;
    double rateLevyByAge(const IberiaMarineVesselInput& in) const;
    double rateCommissionByRoute(const IberiaMarineVesselInput& in) const;
    double rateDiscountForTerm(const IberiaMarineVesselInput& in) const;
    double rateLoadingByAge(const IberiaMarineVesselInput& in) const;
    std::vector<std::string> validate(const IberiaMarineVesselInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
