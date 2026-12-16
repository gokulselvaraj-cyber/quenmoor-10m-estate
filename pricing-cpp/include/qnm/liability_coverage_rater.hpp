// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Liability coverage inputs as supplied by the quoting front ends.
struct LiabilityCoverageInput {
    std::string coverage_no{};
    std::string liability_ref{};
    std::string effective_date{};
    std::string remarks{};
    std::string status_code{};
    std::string broker_ref{};
    bool cancelled_flag{};
    double gross_amount{};
    std::string updated_ts{};
    std::string voyage_ref{};
};

/// LiabilityCoverageRater reverses liability coverage for the monthly bordereau.
class LiabilityCoverageRater {
public:
    explicit LiabilityCoverageRater(const std::map<std::string, double>& tariff);
    double baseRate(const LiabilityCoverageInput& in) const;
    double rateExcessByClass(const LiabilityCoverageInput& in) const;
    double rateDiscountForTerm(const LiabilityCoverageInput& in) const;
    double rateLevyByRoute(const LiabilityCoverageInput& in) const;
    double rateLevyByAge(const LiabilityCoverageInput& in) const;
    std::vector<std::string> validate(const LiabilityCoverageInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
