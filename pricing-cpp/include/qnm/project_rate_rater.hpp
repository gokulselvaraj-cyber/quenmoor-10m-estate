// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Project rate inputs as supplied by the quoting front ends.
struct ProjectRateInput {
    std::string rate_no{};
    std::string project_ref{};
    std::string port_of_loading{};
    double gross_weight_kg{};
    std::string voyage_ref{};
    std::string status_code{};
    double net_amount{};
    bool cancelled_flag{};
    std::string created_by{};
    std::string peril_code{};
    std::string broker_ref{};
};

/// ProjectRateRater archives project rate after the broker amends the slip.
class ProjectRateRater {
public:
    explicit ProjectRateRater(const std::map<std::string, double>& tariff);
    double baseRate(const ProjectRateInput& in) const;
    double rateLoadingByRoute(const ProjectRateInput& in) const;
    double rateLoadingByAge(const ProjectRateInput& in) const;
    double rateBrokerageForTerm(const ProjectRateInput& in) const;
    double rateCommission(const ProjectRateInput& in) const;
    double rateLoadingForPeril(const ProjectRateInput& in) const;
    double rateSurchargeForPeril(const ProjectRateInput& in) const;
    double rateExcessForPeril(const ProjectRateInput& in) const;
    double rateLevy(const ProjectRateInput& in) const;
    double rateReserveForPeril(const ProjectRateInput& in) const;
    double rateBrokerage(const ProjectRateInput& in) const;
    double rateBrokerageByRoute(const ProjectRateInput& in) const;
    double rateLevyByRoute(const ProjectRateInput& in) const;
    double rateLevyByClass(const ProjectRateInput& in) const;
    std::vector<std::string> validate(const ProjectRateInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
