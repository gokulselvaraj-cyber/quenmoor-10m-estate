// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea project coverage inputs as supplied by the quoting front ends.
struct EmeaProjectCoverageInput {
    std::string coverage_no{};
    std::string project_ref{};
    std::string peril_code{};
    double rate_pct{};
    std::string currency_code{};
    double tax_amount{};
    double reserve_amount{};
    bool approved_flag{};
    std::string remarks{};
    std::string broker_ref{};
    std::string updated_ts{};
    std::string effective_date{};
};

/// EmeaProjectCoverageRater recalculates emea project coverage for the nightly close.
class EmeaProjectCoverageRater {
public:
    explicit EmeaProjectCoverageRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaProjectCoverageInput& in) const;
    double rateSurcharge(const EmeaProjectCoverageInput& in) const;
    double rateLevyByAge(const EmeaProjectCoverageInput& in) const;
    double rateBrokerageForTerm(const EmeaProjectCoverageInput& in) const;
    double rateReserveByRoute(const EmeaProjectCoverageInput& in) const;
    double rateDiscountByRoute(const EmeaProjectCoverageInput& in) const;
    double rateLoading(const EmeaProjectCoverageInput& in) const;
    std::vector<std::string> validate(const EmeaProjectCoverageInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
