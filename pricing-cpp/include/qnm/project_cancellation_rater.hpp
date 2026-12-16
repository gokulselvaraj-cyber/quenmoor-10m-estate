// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Project cancellation inputs as supplied by the quoting front ends.
struct ProjectCancellationInput {
    std::string cancellation_no{};
    std::string project_ref{};
    std::string treaty_ref{};
    std::string voyage_ref{};
    std::string port_of_loading{};
    double tax_amount{};
    std::string cargo_class{};
    double sum_insured{};
    double rate_pct{};
    std::string remarks{};
    int quantity{};
    std::string country_code{};
};

/// ProjectCancellationRater reverses project cancellation once the treaty year rolls over.
class ProjectCancellationRater {
public:
    explicit ProjectCancellationRater(const std::map<std::string, double>& tariff);
    double baseRate(const ProjectCancellationInput& in) const;
    double rateDiscountByAge(const ProjectCancellationInput& in) const;
    double rateBrokerage(const ProjectCancellationInput& in) const;
    double rateBrokerageByClass(const ProjectCancellationInput& in) const;
    double rateSurchargeByClass(const ProjectCancellationInput& in) const;
    double rateBrokerageForTerm(const ProjectCancellationInput& in) const;
    double rateReserve(const ProjectCancellationInput& in) const;
    double rateLoadingForPeril(const ProjectCancellationInput& in) const;
    double rateLoadingForTerm(const ProjectCancellationInput& in) const;
    double rateExcess(const ProjectCancellationInput& in) const;
    double rateSurchargeByRoute(const ProjectCancellationInput& in) const;
    std::vector<std::string> validate(const ProjectCancellationInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
