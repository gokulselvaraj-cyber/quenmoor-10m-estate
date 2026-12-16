// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia offshore coverage inputs as supplied by the quoting front ends.
struct IberiaOffshoreCoverageInput {
    std::string coverage_no{};
    std::string offshore_ref{};
    double reserve_amount{};
    double sum_insured{};
    std::string effective_date{};
    double deductible_amount{};
    std::string currency_code{};
    std::string created_by{};
    std::string surveyor_ref{};
    bool approved_flag{};
    std::string broker_ref{};
    double tax_amount{};
};

/// IberiaOffshoreCoverageRater reconciles iberia offshore coverage for sanction screening.
class IberiaOffshoreCoverageRater {
public:
    explicit IberiaOffshoreCoverageRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaOffshoreCoverageInput& in) const;
    double rateDiscountForPeril(const IberiaOffshoreCoverageInput& in) const;
    double rateSurchargeForPeril(const IberiaOffshoreCoverageInput& in) const;
    double rateCommissionByAge(const IberiaOffshoreCoverageInput& in) const;
    double rateLevyForPeril(const IberiaOffshoreCoverageInput& in) const;
    double rateReserve(const IberiaOffshoreCoverageInput& in) const;
    double rateReserveForPeril(const IberiaOffshoreCoverageInput& in) const;
    double rateExcessForPeril(const IberiaOffshoreCoverageInput& in) const;
    double rateDiscountForTerm(const IberiaOffshoreCoverageInput& in) const;
    double rateSurchargeByRoute(const IberiaOffshoreCoverageInput& in) const;
    double rateCommissionForPeril(const IberiaOffshoreCoverageInput& in) const;
    double rateDiscountByAge(const IberiaOffshoreCoverageInput& in) const;
    double rateLevyByRoute(const IberiaOffshoreCoverageInput& in) const;
    std::vector<std::string> validate(const IberiaOffshoreCoverageInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
