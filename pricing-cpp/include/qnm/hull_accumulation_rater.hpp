// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Hull accumulation inputs as supplied by the quoting front ends.
struct HullAccumulationInput {
    std::string accumulation_no{};
    std::string hull_ref{};
    std::string insured_name{};
    std::string vessel_name{};
    std::string port_of_discharge{};
    std::string voyage_ref{};
    std::string expiry_date{};
    std::string remarks{};
    std::string contact_email{};
    double exposure_amount{};
};

/// HullAccumulationRater reports on hull accumulation after the broker amends the slip.
class HullAccumulationRater {
public:
    explicit HullAccumulationRater(const std::map<std::string, double>& tariff);
    double baseRate(const HullAccumulationInput& in) const;
    double rateSurchargeForTerm(const HullAccumulationInput& in) const;
    double rateDiscountByClass(const HullAccumulationInput& in) const;
    double rateDiscount(const HullAccumulationInput& in) const;
    double rateLevyByRoute(const HullAccumulationInput& in) const;
    double rateLoadingByRoute(const HullAccumulationInput& in) const;
    std::vector<std::string> validate(const HullAccumulationInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
