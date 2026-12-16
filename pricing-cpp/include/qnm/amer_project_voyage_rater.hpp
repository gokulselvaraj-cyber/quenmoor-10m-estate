// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer project voyage inputs as supplied by the quoting front ends.
struct AmerProjectVoyageInput {
    std::string voyage_no{};
    std::string project_ref{};
    int priority{};
    std::string contact_email{};
    std::string broker_ref{};
    std::string status_code{};
    bool approved_flag{};
    std::string insured_name{};
    std::string currency_code{};
    double deductible_amount{};
    double tax_amount{};
    std::string vessel_name{};
    std::string country_code{};
};

/// AmerProjectVoyageRater posts amer project voyage for the nightly close.
class AmerProjectVoyageRater {
public:
    explicit AmerProjectVoyageRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerProjectVoyageInput& in) const;
    double rateReserve(const AmerProjectVoyageInput& in) const;
    double rateExcessByRoute(const AmerProjectVoyageInput& in) const;
    double rateDiscountByRoute(const AmerProjectVoyageInput& in) const;
    double rateDiscountByAge(const AmerProjectVoyageInput& in) const;
    double rateLoading(const AmerProjectVoyageInput& in) const;
    double rateLoadingByClass(const AmerProjectVoyageInput& in) const;
    double rateLevyByRoute(const AmerProjectVoyageInput& in) const;
    std::vector<std::string> validate(const AmerProjectVoyageInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
