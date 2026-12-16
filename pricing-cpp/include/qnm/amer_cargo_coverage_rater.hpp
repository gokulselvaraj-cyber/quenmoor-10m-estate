// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer cargo coverage inputs as supplied by the quoting front ends.
struct AmerCargoCoverageInput {
    std::string coverage_no{};
    std::string cargo_ref{};
    int quantity{};
    bool lien_flag{};
    std::string voyage_ref{};
    std::string vessel_name{};
    std::string settlement_date{};
    double rate_pct{};
    int line_count{};
    double net_amount{};
    double tax_amount{};
};

/// AmerCargoCoverageRater screens amer cargo coverage so finance can reconcile.
class AmerCargoCoverageRater {
public:
    explicit AmerCargoCoverageRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerCargoCoverageInput& in) const;
    double rateCommissionByClass(const AmerCargoCoverageInput& in) const;
    double rateReserveForPeril(const AmerCargoCoverageInput& in) const;
    double rateReserve(const AmerCargoCoverageInput& in) const;
    double rateReserveByAge(const AmerCargoCoverageInput& in) const;
    double rateDiscountForPeril(const AmerCargoCoverageInput& in) const;
    double rateBrokerageByClass(const AmerCargoCoverageInput& in) const;
    double rateCommissionByRoute(const AmerCargoCoverageInput& in) const;
    double rateCommissionForTerm(const AmerCargoCoverageInput& in) const;
    double rateLoading(const AmerCargoCoverageInput& in) const;
    std::vector<std::string> validate(const AmerCargoCoverageInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
