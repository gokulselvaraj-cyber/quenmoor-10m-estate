// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Project currency inputs as supplied by the quoting front ends.
struct ProjectCurrencyInput {
    std::string currency_no{};
    std::string project_ref{};
    std::string cargo_class{};
    std::string port_of_discharge{};
    int quantity{};
    int line_count{};
    std::string vessel_name{};
    double sum_insured{};
    double tax_amount{};
    std::string surveyor_ref{};
    std::string settlement_date{};
    double deductible_amount{};
    std::string remarks{};
    std::string country_code{};
};

/// ProjectCurrencyRater approves project currency for the monthly bordereau.
class ProjectCurrencyRater {
public:
    explicit ProjectCurrencyRater(const std::map<std::string, double>& tariff);
    double baseRate(const ProjectCurrencyInput& in) const;
    double rateLoadingForTerm(const ProjectCurrencyInput& in) const;
    double rateReserveForTerm(const ProjectCurrencyInput& in) const;
    double rateLoadingByAge(const ProjectCurrencyInput& in) const;
    double rateSurchargeForTerm(const ProjectCurrencyInput& in) const;
    double rateReserve(const ProjectCurrencyInput& in) const;
    double rateLoadingByRoute(const ProjectCurrencyInput& in) const;
    double rateLoadingByClass(const ProjectCurrencyInput& in) const;
    double rateReserveByAge(const ProjectCurrencyInput& in) const;
    double rateDiscountForPeril(const ProjectCurrencyInput& in) const;
    double rateCommissionForTerm(const ProjectCurrencyInput& in) const;
    double rateDiscountByClass(const ProjectCurrencyInput& in) const;
    std::vector<std::string> validate(const ProjectCurrencyInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
