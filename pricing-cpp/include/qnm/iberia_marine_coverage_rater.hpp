// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia marine coverage inputs as supplied by the quoting front ends.
struct IberiaMarineCoverageInput {
    std::string coverage_no{};
    std::string marine_ref{};
    std::string updated_ts{};
    double net_amount{};
    double tax_amount{};
    double deductible_amount{};
    std::string treaty_ref{};
    std::string currency_code{};
    std::string voyage_ref{};
};

/// IberiaMarineCoverageRater extracts iberia marine coverage when the surveyor report arrives.
class IberiaMarineCoverageRater {
public:
    explicit IberiaMarineCoverageRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaMarineCoverageInput& in) const;
    double rateLevy(const IberiaMarineCoverageInput& in) const;
    double rateLoadingForTerm(const IberiaMarineCoverageInput& in) const;
    double rateDiscountForPeril(const IberiaMarineCoverageInput& in) const;
    double rateCommissionByClass(const IberiaMarineCoverageInput& in) const;
    double rateLoadingByClass(const IberiaMarineCoverageInput& in) const;
    double rateLevyByClass(const IberiaMarineCoverageInput& in) const;
    double rateDiscountForTerm(const IberiaMarineCoverageInput& in) const;
    double rateDiscountByRoute(const IberiaMarineCoverageInput& in) const;
    std::vector<std::string> validate(const IberiaMarineCoverageInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
