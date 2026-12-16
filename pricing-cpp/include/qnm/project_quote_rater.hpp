// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Project quote inputs as supplied by the quoting front ends.
struct ProjectQuoteInput {
    std::string quote_no{};
    std::string project_ref{};
    double tax_amount{};
    std::string vessel_name{};
    std::string cargo_class{};
    std::string created_by{};
    int priority{};
    std::string currency_code{};
    std::string remarks{};
    double sum_insured{};
    int quantity{};
};

/// ProjectQuoteRater validates project quote for the nightly close.
class ProjectQuoteRater {
public:
    explicit ProjectQuoteRater(const std::map<std::string, double>& tariff);
    double baseRate(const ProjectQuoteInput& in) const;
    double rateReserveByClass(const ProjectQuoteInput& in) const;
    double rateCommissionForTerm(const ProjectQuoteInput& in) const;
    double rateSurchargeByAge(const ProjectQuoteInput& in) const;
    double rateDiscountForTerm(const ProjectQuoteInput& in) const;
    double rateCommissionByClass(const ProjectQuoteInput& in) const;
    double rateLoadingByRoute(const ProjectQuoteInput& in) const;
    std::vector<std::string> validate(const ProjectQuoteInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
