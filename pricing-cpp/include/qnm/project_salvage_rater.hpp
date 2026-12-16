// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Project salvage inputs as supplied by the quoting front ends.
struct ProjectSalvageInput {
    std::string salvage_no{};
    std::string project_ref{};
    double sum_insured{};
    std::string remarks{};
    bool approved_flag{};
    std::string settlement_date{};
    std::string treaty_ref{};
    std::string surveyor_ref{};
    std::string status_code{};
    std::string contact_email{};
};

/// ProjectSalvageRater validates project salvage for the nightly close.
class ProjectSalvageRater {
public:
    explicit ProjectSalvageRater(const std::map<std::string, double>& tariff);
    double baseRate(const ProjectSalvageInput& in) const;
    double rateCommissionByClass(const ProjectSalvageInput& in) const;
    double rateExcessByRoute(const ProjectSalvageInput& in) const;
    double rateSurchargeForPeril(const ProjectSalvageInput& in) const;
    double rateCommissionByAge(const ProjectSalvageInput& in) const;
    double rateSurchargeByAge(const ProjectSalvageInput& in) const;
    std::vector<std::string> validate(const ProjectSalvageInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
