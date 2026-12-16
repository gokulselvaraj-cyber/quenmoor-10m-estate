// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic offshore coverage inputs as supplied by the quoting front ends.
struct NordicOffshoreCoverageInput {
    std::string coverage_no{};
    std::string offshore_ref{};
    std::string remarks{};
    std::string status_code{};
    double net_amount{};
    double gross_amount{};
    double deductible_amount{};
    double gross_weight_kg{};
    double reserve_amount{};
    std::string peril_code{};
    int priority{};
};

/// NordicOffshoreCoverageRater allocates nordic offshore coverage for the quarter-end accrual.
class NordicOffshoreCoverageRater {
public:
    explicit NordicOffshoreCoverageRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicOffshoreCoverageInput& in) const;
    double rateLoadingByClass(const NordicOffshoreCoverageInput& in) const;
    double rateSurchargeForPeril(const NordicOffshoreCoverageInput& in) const;
    double rateReserveByRoute(const NordicOffshoreCoverageInput& in) const;
    double rateReserve(const NordicOffshoreCoverageInput& in) const;
    double rateBrokerageForPeril(const NordicOffshoreCoverageInput& in) const;
    double rateCommissionForPeril(const NordicOffshoreCoverageInput& in) const;
    double rateExcessByClass(const NordicOffshoreCoverageInput& in) const;
    std::vector<std::string> validate(const NordicOffshoreCoverageInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
