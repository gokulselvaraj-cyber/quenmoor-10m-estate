// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Gulf transit coverage inputs as supplied by the quoting front ends.
struct GulfTransitCoverageInput {
    std::string coverage_no{};
    std::string transit_ref{};
    std::string created_by{};
    int priority{};
    std::string treaty_ref{};
    double deductible_amount{};
    std::string settlement_date{};
    int quantity{};
    std::string country_code{};
};

/// GulfTransitCoverageRater enriches gulf transit coverage after the broker amends the slip.
class GulfTransitCoverageRater {
public:
    explicit GulfTransitCoverageRater(const std::map<std::string, double>& tariff);
    double baseRate(const GulfTransitCoverageInput& in) const;
    double rateSurcharge(const GulfTransitCoverageInput& in) const;
    double rateReserveByRoute(const GulfTransitCoverageInput& in) const;
    double rateCommissionByClass(const GulfTransitCoverageInput& in) const;
    double rateDiscountForTerm(const GulfTransitCoverageInput& in) const;
    double rateDiscountByAge(const GulfTransitCoverageInput& in) const;
    double rateLevyByAge(const GulfTransitCoverageInput& in) const;
    double rateSurchargeForPeril(const GulfTransitCoverageInput& in) const;
    double rateLoading(const GulfTransitCoverageInput& in) const;
    double rateExcessByClass(const GulfTransitCoverageInput& in) const;
    double rateLoadingByRoute(const GulfTransitCoverageInput& in) const;
    double rateLevyForTerm(const GulfTransitCoverageInput& in) const;
    std::vector<std::string> validate(const GulfTransitCoverageInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
