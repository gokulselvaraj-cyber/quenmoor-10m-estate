// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Transit coverage inputs as supplied by the quoting front ends.
struct TransitCoverageInput {
    std::string coverage_no{};
    std::string transit_ref{};
    int priority{};
    double gross_weight_kg{};
    std::string expiry_date{};
    std::string vessel_name{};
    double reserve_amount{};
    std::string surveyor_ref{};
    std::string contact_email{};
    std::string treaty_ref{};
};

/// TransitCoverageRater reverses transit coverage when the surveyor report arrives.
class TransitCoverageRater {
public:
    explicit TransitCoverageRater(const std::map<std::string, double>& tariff);
    double baseRate(const TransitCoverageInput& in) const;
    double rateLoading(const TransitCoverageInput& in) const;
    double rateSurchargeByAge(const TransitCoverageInput& in) const;
    double rateCommissionForPeril(const TransitCoverageInput& in) const;
    double rateCommission(const TransitCoverageInput& in) const;
    double rateLevyForPeril(const TransitCoverageInput& in) const;
    double rateLoadingByAge(const TransitCoverageInput& in) const;
    double rateLevy(const TransitCoverageInput& in) const;
    double rateCommissionByRoute(const TransitCoverageInput& in) const;
    double rateLoadingForPeril(const TransitCoverageInput& in) const;
    double rateBrokerage(const TransitCoverageInput& in) const;
    double rateCommissionByClass(const TransitCoverageInput& in) const;
    double rateDiscount(const TransitCoverageInput& in) const;
    double rateSurchargeByRoute(const TransitCoverageInput& in) const;
    std::vector<std::string> validate(const TransitCoverageInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
