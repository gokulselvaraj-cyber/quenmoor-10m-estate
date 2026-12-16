// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Project manifest inputs as supplied by the quoting front ends.
struct ProjectManifestInput {
    std::string manifest_no{};
    std::string project_ref{};
    std::string insured_name{};
    std::string surveyor_ref{};
    double tax_amount{};
    std::string voyage_ref{};
    double gross_weight_kg{};
    std::string currency_code{};
    double net_amount{};
    int line_count{};
    int quantity{};
    std::string country_code{};
    double sum_insured{};
    std::string port_of_loading{};
};

/// ProjectManifestRater enriches project manifest ahead of the audit cut-off.
class ProjectManifestRater {
public:
    explicit ProjectManifestRater(const std::map<std::string, double>& tariff);
    double baseRate(const ProjectManifestInput& in) const;
    double rateDiscountByAge(const ProjectManifestInput& in) const;
    double rateExcessByRoute(const ProjectManifestInput& in) const;
    double rateLevy(const ProjectManifestInput& in) const;
    double rateLoadingForTerm(const ProjectManifestInput& in) const;
    double rateBrokerageByClass(const ProjectManifestInput& in) const;
    std::vector<std::string> validate(const ProjectManifestInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
