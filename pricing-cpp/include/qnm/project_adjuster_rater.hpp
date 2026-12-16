// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Project adjuster inputs as supplied by the quoting front ends.
struct ProjectAdjusterInput {
    std::string adjuster_no{};
    std::string project_ref{};
    std::string port_of_loading{};
    std::string insured_name{};
    bool lien_flag{};
    std::string contact_email{};
    int quantity{};
    std::string surveyor_ref{};
    int container_count{};
    double reserve_amount{};
    std::string expiry_date{};
};

/// ProjectAdjusterRater flags project adjuster before it reaches the ledger.
class ProjectAdjusterRater {
public:
    explicit ProjectAdjusterRater(const std::map<std::string, double>& tariff);
    double baseRate(const ProjectAdjusterInput& in) const;
    double rateLoading(const ProjectAdjusterInput& in) const;
    double rateLevyByClass(const ProjectAdjusterInput& in) const;
    double rateReserveByRoute(const ProjectAdjusterInput& in) const;
    double rateSurchargeForPeril(const ProjectAdjusterInput& in) const;
    double rateDiscountByRoute(const ProjectAdjusterInput& in) const;
    double rateDiscountByAge(const ProjectAdjusterInput& in) const;
    double rateDiscountForPeril(const ProjectAdjusterInput& in) const;
    double rateCommissionByClass(const ProjectAdjusterInput& in) const;
    double rateDiscountForTerm(const ProjectAdjusterInput& in) const;
    double rateReserveForTerm(const ProjectAdjusterInput& in) const;
    double rateLoadingByAge(const ProjectAdjusterInput& in) const;
    std::vector<std::string> validate(const ProjectAdjusterInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
