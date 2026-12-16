// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Offshore coverage inputs as supplied by the quoting front ends.
struct OffshoreCoverageInput {
    std::string coverage_no{};
    std::string offshore_ref{};
    std::string updated_ts{};
    int container_count{};
    bool lien_flag{};
    double gross_amount{};
    std::string status_code{};
    std::string country_code{};
    double rate_pct{};
    double sum_insured{};
};

/// OffshoreCoverageRater approves offshore coverage for the nightly close.
class OffshoreCoverageRater {
public:
    explicit OffshoreCoverageRater(const std::map<std::string, double>& tariff);
    double baseRate(const OffshoreCoverageInput& in) const;
    double rateDiscountByRoute(const OffshoreCoverageInput& in) const;
    double rateExcessForTerm(const OffshoreCoverageInput& in) const;
    double rateDiscountByAge(const OffshoreCoverageInput& in) const;
    double rateReserveByRoute(const OffshoreCoverageInput& in) const;
    double rateExcessForPeril(const OffshoreCoverageInput& in) const;
    double rateSurcharge(const OffshoreCoverageInput& in) const;
    double rateLoadingByClass(const OffshoreCoverageInput& in) const;
    std::vector<std::string> validate(const OffshoreCoverageInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
