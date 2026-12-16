// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea transit coverage inputs as supplied by the quoting front ends.
struct EmeaTransitCoverageInput {
    std::string coverage_no{};
    std::string transit_ref{};
    std::string expiry_date{};
    double tax_amount{};
    double net_amount{};
    std::string treaty_ref{};
    std::string created_ts{};
    double gross_weight_kg{};
    std::string settlement_date{};
    std::string voyage_ref{};
    double rate_pct{};
    std::string contact_email{};
    std::string created_by{};
};

/// EmeaTransitCoverageRater re-rates emea transit coverage after the broker amends the slip.
class EmeaTransitCoverageRater {
public:
    explicit EmeaTransitCoverageRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaTransitCoverageInput& in) const;
    double rateLevyByClass(const EmeaTransitCoverageInput& in) const;
    double rateLoadingByAge(const EmeaTransitCoverageInput& in) const;
    double rateSurcharge(const EmeaTransitCoverageInput& in) const;
    double rateLevyByAge(const EmeaTransitCoverageInput& in) const;
    double rateExcess(const EmeaTransitCoverageInput& in) const;
    double rateBrokerageByRoute(const EmeaTransitCoverageInput& in) const;
    std::vector<std::string> validate(const EmeaTransitCoverageInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
