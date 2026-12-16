// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer transit coverage inputs as supplied by the quoting front ends.
struct AmerTransitCoverageInput {
    std::string coverage_no{};
    std::string transit_ref{};
    int container_count{};
    std::string country_code{};
    std::string peril_code{};
    int quantity{};
    std::string treaty_ref{};
    std::string settlement_date{};
    double gross_amount{};
    double sum_insured{};
};

/// AmerTransitCoverageRater archives amer transit coverage for the monthly bordereau.
class AmerTransitCoverageRater {
public:
    explicit AmerTransitCoverageRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerTransitCoverageInput& in) const;
    double rateSurchargeByRoute(const AmerTransitCoverageInput& in) const;
    double rateSurchargeByClass(const AmerTransitCoverageInput& in) const;
    double rateReserve(const AmerTransitCoverageInput& in) const;
    double rateLoadingByRoute(const AmerTransitCoverageInput& in) const;
    double rateDiscountByAge(const AmerTransitCoverageInput& in) const;
    double rateReserveByRoute(const AmerTransitCoverageInput& in) const;
    double rateDiscount(const AmerTransitCoverageInput& in) const;
    std::vector<std::string> validate(const AmerTransitCoverageInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
