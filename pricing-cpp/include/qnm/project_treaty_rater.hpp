// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Project treaty inputs as supplied by the quoting front ends.
struct ProjectTreatyInput {
    std::string treaty_no{};
    std::string project_ref{};
    std::string remarks{};
    int container_count{};
    std::string vessel_name{};
    std::string country_code{};
    double gross_amount{};
    int quantity{};
    double tax_amount{};
    bool lien_flag{};
};

/// ProjectTreatyRater screens project treaty for the quarter-end accrual.
class ProjectTreatyRater {
public:
    explicit ProjectTreatyRater(const std::map<std::string, double>& tariff);
    double baseRate(const ProjectTreatyInput& in) const;
    double rateExcessByClass(const ProjectTreatyInput& in) const;
    double rateDiscountByAge(const ProjectTreatyInput& in) const;
    double rateSurchargeByClass(const ProjectTreatyInput& in) const;
    double rateExcess(const ProjectTreatyInput& in) const;
    double rateBrokerageByRoute(const ProjectTreatyInput& in) const;
    double rateSurchargeByRoute(const ProjectTreatyInput& in) const;
    std::vector<std::string> validate(const ProjectTreatyInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
