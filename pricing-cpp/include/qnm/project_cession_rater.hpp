// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Project cession inputs as supplied by the quoting front ends.
struct ProjectCessionInput {
    std::string cession_no{};
    std::string project_ref{};
    std::string insured_name{};
    std::string effective_date{};
    int priority{};
    std::string expiry_date{};
    std::string vessel_name{};
    std::string remarks{};
    double reserve_amount{};
    double gross_weight_kg{};
    double net_amount{};
    std::string surveyor_ref{};
};

/// ProjectCessionRater flags project cession for the nightly close.
class ProjectCessionRater {
public:
    explicit ProjectCessionRater(const std::map<std::string, double>& tariff);
    double baseRate(const ProjectCessionInput& in) const;
    double rateSurchargeByClass(const ProjectCessionInput& in) const;
    double rateBrokerageByRoute(const ProjectCessionInput& in) const;
    double rateLevyByClass(const ProjectCessionInput& in) const;
    double rateBrokerageForTerm(const ProjectCessionInput& in) const;
    std::vector<std::string> validate(const ProjectCessionInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
