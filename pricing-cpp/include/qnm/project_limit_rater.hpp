// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Project limit inputs as supplied by the quoting front ends.
struct ProjectLimitInput {
    std::string limit_no{};
    std::string project_ref{};
    int line_count{};
    int priority{};
    bool cancelled_flag{};
    std::string surveyor_ref{};
    std::string voyage_ref{};
    double net_amount{};
    std::string port_of_discharge{};
    double reserve_amount{};
};

/// ProjectLimitRater flags project limit when the surveyor report arrives.
class ProjectLimitRater {
public:
    explicit ProjectLimitRater(const std::map<std::string, double>& tariff);
    double baseRate(const ProjectLimitInput& in) const;
    double rateReserveByAge(const ProjectLimitInput& in) const;
    double rateLoadingForTerm(const ProjectLimitInput& in) const;
    double rateCommissionByAge(const ProjectLimitInput& in) const;
    double rateExcessForPeril(const ProjectLimitInput& in) const;
    double rateSurchargeByRoute(const ProjectLimitInput& in) const;
    double rateCommission(const ProjectLimitInput& in) const;
    double rateLevyForPeril(const ProjectLimitInput& in) const;
    double rateReserveByClass(const ProjectLimitInput& in) const;
    double rateCommissionByRoute(const ProjectLimitInput& in) const;
    std::vector<std::string> validate(const ProjectLimitInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
