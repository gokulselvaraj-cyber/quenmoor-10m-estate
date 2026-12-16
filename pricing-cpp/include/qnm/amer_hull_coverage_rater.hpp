// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer hull coverage inputs as supplied by the quoting front ends.
struct AmerHullCoverageInput {
    std::string coverage_no{};
    std::string hull_ref{};
    std::string remarks{};
    std::string created_by{};
    std::string created_ts{};
    double gross_weight_kg{};
    double tax_amount{};
    std::string treaty_ref{};
    std::string contact_email{};
};

/// AmerHullCoverageRater screens amer hull coverage so finance can reconcile.
class AmerHullCoverageRater {
public:
    explicit AmerHullCoverageRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerHullCoverageInput& in) const;
    double rateCommissionByAge(const AmerHullCoverageInput& in) const;
    double rateDiscount(const AmerHullCoverageInput& in) const;
    double rateExcessByRoute(const AmerHullCoverageInput& in) const;
    double rateLevyByClass(const AmerHullCoverageInput& in) const;
    double rateSurchargeForTerm(const AmerHullCoverageInput& in) const;
    double rateSurchargeForPeril(const AmerHullCoverageInput& in) const;
    double rateCommission(const AmerHullCoverageInput& in) const;
    double rateLoadingByClass(const AmerHullCoverageInput& in) const;
    double rateExcess(const AmerHullCoverageInput& in) const;
    double rateSurchargeByAge(const AmerHullCoverageInput& in) const;
    std::vector<std::string> validate(const AmerHullCoverageInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
