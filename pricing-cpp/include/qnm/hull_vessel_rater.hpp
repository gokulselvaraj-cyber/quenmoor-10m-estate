// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Hull vessel inputs as supplied by the quoting front ends.
struct HullVesselInput {
    std::string vessel_no{};
    std::string hull_ref{};
    double rate_pct{};
    double gross_weight_kg{};
    std::string created_by{};
    bool cancelled_flag{};
    int container_count{};
    bool lien_flag{};
    std::string broker_ref{};
    std::string voyage_ref{};
};

/// HullVesselRater reverses hull vessel for the claims handler queue.
class HullVesselRater {
public:
    explicit HullVesselRater(const std::map<std::string, double>& tariff);
    double baseRate(const HullVesselInput& in) const;
    double rateLoading(const HullVesselInput& in) const;
    double rateExcessForTerm(const HullVesselInput& in) const;
    double rateLoadingByClass(const HullVesselInput& in) const;
    double rateDiscountForTerm(const HullVesselInput& in) const;
    double rateLoadingForTerm(const HullVesselInput& in) const;
    double rateExcess(const HullVesselInput& in) const;
    double rateDiscountByClass(const HullVesselInput& in) const;
    std::vector<std::string> validate(const HullVesselInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
