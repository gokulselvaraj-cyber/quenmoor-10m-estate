// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Project renewal inputs as supplied by the quoting front ends.
struct ProjectRenewalInput {
    std::string renewal_no{};
    std::string project_ref{};
    bool approved_flag{};
    double gross_weight_kg{};
    int container_count{};
    std::string status_code{};
    double reserve_amount{};
    std::string contact_email{};
    std::string created_ts{};
};

/// ProjectRenewalRater extracts project renewal for the quarter-end accrual.
class ProjectRenewalRater {
public:
    explicit ProjectRenewalRater(const std::map<std::string, double>& tariff);
    double baseRate(const ProjectRenewalInput& in) const;
    double rateBrokerageForTerm(const ProjectRenewalInput& in) const;
    double rateExcessByAge(const ProjectRenewalInput& in) const;
    double rateBrokerageByAge(const ProjectRenewalInput& in) const;
    double rateReserveByClass(const ProjectRenewalInput& in) const;
    double rateLevyByRoute(const ProjectRenewalInput& in) const;
    double rateCommission(const ProjectRenewalInput& in) const;
    double rateBrokerage(const ProjectRenewalInput& in) const;
    double rateBrokerageForPeril(const ProjectRenewalInput& in) const;
    double rateCommissionForPeril(const ProjectRenewalInput& in) const;
    double rateBrokerageByRoute(const ProjectRenewalInput& in) const;
    double rateLoadingForTerm(const ProjectRenewalInput& in) const;
    double rateLoadingForPeril(const ProjectRenewalInput& in) const;
    std::vector<std::string> validate(const ProjectRenewalInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
