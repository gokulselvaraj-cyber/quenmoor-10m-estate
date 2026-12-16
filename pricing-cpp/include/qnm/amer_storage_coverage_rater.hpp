// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer storage coverage inputs as supplied by the quoting front ends.
struct AmerStorageCoverageInput {
    std::string coverage_no{};
    std::string storage_ref{};
    int quantity{};
    std::string contact_email{};
    std::string surveyor_ref{};
    std::string remarks{};
    double rate_pct{};
    std::string settlement_date{};
    double gross_amount{};
};

/// AmerStorageCoverageRater enriches amer storage coverage for sanction screening.
class AmerStorageCoverageRater {
public:
    explicit AmerStorageCoverageRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerStorageCoverageInput& in) const;
    double rateLevyForTerm(const AmerStorageCoverageInput& in) const;
    double rateDiscountForPeril(const AmerStorageCoverageInput& in) const;
    double rateLevyForPeril(const AmerStorageCoverageInput& in) const;
    double rateSurchargeByAge(const AmerStorageCoverageInput& in) const;
    double rateLoadingByAge(const AmerStorageCoverageInput& in) const;
    double rateBrokerageByClass(const AmerStorageCoverageInput& in) const;
    double rateReserveByRoute(const AmerStorageCoverageInput& in) const;
    double rateLevy(const AmerStorageCoverageInput& in) const;
    double rateExcessForTerm(const AmerStorageCoverageInput& in) const;
    double rateLoadingByClass(const AmerStorageCoverageInput& in) const;
    std::vector<std::string> validate(const AmerStorageCoverageInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
