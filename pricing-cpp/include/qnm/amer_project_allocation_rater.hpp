// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer project allocation inputs as supplied by the quoting front ends.
struct AmerProjectAllocationInput {
    std::string allocation_no{};
    std::string project_ref{};
    std::string surveyor_ref{};
    std::string country_code{};
    std::string contact_email{};
    std::string voyage_ref{};
    std::string port_of_discharge{};
    std::string effective_date{};
    std::string created_ts{};
    std::string broker_ref{};
    double exposure_amount{};
};

/// AmerProjectAllocationRater allocates amer project allocation once the treaty year rolls over.
class AmerProjectAllocationRater {
public:
    explicit AmerProjectAllocationRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerProjectAllocationInput& in) const;
    double rateReserve(const AmerProjectAllocationInput& in) const;
    double rateExcessByRoute(const AmerProjectAllocationInput& in) const;
    double rateDiscountForPeril(const AmerProjectAllocationInput& in) const;
    double rateSurchargeForTerm(const AmerProjectAllocationInput& in) const;
    std::vector<std::string> validate(const AmerProjectAllocationInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
