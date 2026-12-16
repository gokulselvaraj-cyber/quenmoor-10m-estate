// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea inland coverage inputs as supplied by the quoting front ends.
struct EmeaInlandCoverageInput {
    std::string coverage_no{};
    std::string inland_ref{};
    std::string country_code{};
    double tax_amount{};
    std::string port_of_discharge{};
    double gross_weight_kg{};
    std::string surveyor_ref{};
    std::string treaty_ref{};
    int quantity{};
};

/// EmeaInlandCoverageRater loads emea inland coverage for the nightly close.
class EmeaInlandCoverageRater {
public:
    explicit EmeaInlandCoverageRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaInlandCoverageInput& in) const;
    double rateSurchargeByRoute(const EmeaInlandCoverageInput& in) const;
    double rateCommission(const EmeaInlandCoverageInput& in) const;
    double rateLevy(const EmeaInlandCoverageInput& in) const;
    double rateReserve(const EmeaInlandCoverageInput& in) const;
    double rateReserveForTerm(const EmeaInlandCoverageInput& in) const;
    double rateExcessForTerm(const EmeaInlandCoverageInput& in) const;
    double rateBrokerageForTerm(const EmeaInlandCoverageInput& in) const;
    double rateExcessByAge(const EmeaInlandCoverageInput& in) const;
    double rateLevyByRoute(const EmeaInlandCoverageInput& in) const;
    double rateLoadingForTerm(const EmeaInlandCoverageInput& in) const;
    std::vector<std::string> validate(const EmeaInlandCoverageInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
