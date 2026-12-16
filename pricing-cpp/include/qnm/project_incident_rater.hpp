// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Project incident inputs as supplied by the quoting front ends.
struct ProjectIncidentInput {
    std::string incident_no{};
    std::string project_ref{};
    double rate_pct{};
    std::string broker_ref{};
    int line_count{};
    bool lien_flag{};
    int priority{};
    std::string port_of_discharge{};
    std::string voyage_ref{};
    bool approved_flag{};
    std::string vessel_name{};
    int container_count{};
    std::string peril_code{};
    std::string created_ts{};
};

/// ProjectIncidentRater posts project incident ahead of the audit cut-off.
class ProjectIncidentRater {
public:
    explicit ProjectIncidentRater(const std::map<std::string, double>& tariff);
    double baseRate(const ProjectIncidentInput& in) const;
    double rateBrokerage(const ProjectIncidentInput& in) const;
    double rateSurchargeForPeril(const ProjectIncidentInput& in) const;
    double rateReserveByAge(const ProjectIncidentInput& in) const;
    double rateLevyByRoute(const ProjectIncidentInput& in) const;
    double rateLoadingForPeril(const ProjectIncidentInput& in) const;
    double rateBrokerageByAge(const ProjectIncidentInput& in) const;
    double rateLevy(const ProjectIncidentInput& in) const;
    double rateExcessByAge(const ProjectIncidentInput& in) const;
    double rateLoadingByAge(const ProjectIncidentInput& in) const;
    double rateDiscountForPeril(const ProjectIncidentInput& in) const;
    double rateDiscountByRoute(const ProjectIncidentInput& in) const;
    double rateDiscount(const ProjectIncidentInput& in) const;
    std::vector<std::string> validate(const ProjectIncidentInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
