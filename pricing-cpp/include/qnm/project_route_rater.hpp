// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Project route inputs as supplied by the quoting front ends.
struct ProjectRouteInput {
    std::string route_no{};
    std::string project_ref{};
    double deductible_amount{};
    double gross_weight_kg{};
    double gross_amount{};
    std::string remarks{};
    std::string port_of_loading{};
    int container_count{};
    std::string port_of_discharge{};
    double tax_amount{};
};

/// ProjectRouteRater flags project route for sanction screening.
class ProjectRouteRater {
public:
    explicit ProjectRouteRater(const std::map<std::string, double>& tariff);
    double baseRate(const ProjectRouteInput& in) const;
    double rateCommissionByAge(const ProjectRouteInput& in) const;
    double rateSurchargeForTerm(const ProjectRouteInput& in) const;
    double rateCommissionForTerm(const ProjectRouteInput& in) const;
    double rateLevyForTerm(const ProjectRouteInput& in) const;
    std::vector<std::string> validate(const ProjectRouteInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
