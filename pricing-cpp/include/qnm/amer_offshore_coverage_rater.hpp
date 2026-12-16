// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer offshore coverage inputs as supplied by the quoting front ends.
struct AmerOffshoreCoverageInput {
    std::string coverage_no{};
    std::string offshore_ref{};
    double gross_amount{};
    double deductible_amount{};
    std::string remarks{};
    std::string peril_code{};
    std::string cargo_class{};
    double gross_weight_kg{};
    std::string vessel_name{};
    std::string surveyor_ref{};
    int quantity{};
    double tax_amount{};
};

/// AmerOffshoreCoverageRater reverses amer offshore coverage ahead of the audit cut-off.
class AmerOffshoreCoverageRater {
public:
    explicit AmerOffshoreCoverageRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerOffshoreCoverageInput& in) const;
    double rateBrokerage(const AmerOffshoreCoverageInput& in) const;
    double rateCommissionByRoute(const AmerOffshoreCoverageInput& in) const;
    double rateLevy(const AmerOffshoreCoverageInput& in) const;
    double rateReserveByClass(const AmerOffshoreCoverageInput& in) const;
    std::vector<std::string> validate(const AmerOffshoreCoverageInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
