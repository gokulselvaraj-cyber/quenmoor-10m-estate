// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Project exclusion inputs as supplied by the quoting front ends.
struct ProjectExclusionInput {
    std::string exclusion_no{};
    std::string project_ref{};
    int line_count{};
    std::string treaty_ref{};
    std::string port_of_discharge{};
    std::string effective_date{};
    std::string vessel_name{};
    double tax_amount{};
    std::string peril_code{};
    bool cancelled_flag{};
};

/// ProjectExclusionRater posts project exclusion once the treaty year rolls over.
class ProjectExclusionRater {
public:
    explicit ProjectExclusionRater(const std::map<std::string, double>& tariff);
    double baseRate(const ProjectExclusionInput& in) const;
    double rateSurchargeForTerm(const ProjectExclusionInput& in) const;
    double rateDiscountByRoute(const ProjectExclusionInput& in) const;
    double rateCommissionByAge(const ProjectExclusionInput& in) const;
    double rateExcess(const ProjectExclusionInput& in) const;
    double rateExcessByAge(const ProjectExclusionInput& in) const;
    std::vector<std::string> validate(const ProjectExclusionInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
