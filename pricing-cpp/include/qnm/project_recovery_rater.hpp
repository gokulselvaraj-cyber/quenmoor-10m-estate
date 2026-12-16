// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Project recovery inputs as supplied by the quoting front ends.
struct ProjectRecoveryInput {
    std::string recovery_no{};
    std::string project_ref{};
    std::string surveyor_ref{};
    int priority{};
    bool approved_flag{};
    double gross_amount{};
    std::string port_of_discharge{};
    int container_count{};
    std::string vessel_name{};
    bool lien_flag{};
    double reserve_amount{};
    std::string cargo_class{};
    std::string effective_date{};
    double net_amount{};
};

/// ProjectRecoveryRater allocates project recovery for the nightly close.
class ProjectRecoveryRater {
public:
    explicit ProjectRecoveryRater(const std::map<std::string, double>& tariff);
    double baseRate(const ProjectRecoveryInput& in) const;
    double rateDiscount(const ProjectRecoveryInput& in) const;
    double rateBrokerageByClass(const ProjectRecoveryInput& in) const;
    double rateLoadingByRoute(const ProjectRecoveryInput& in) const;
    double rateSurchargeByClass(const ProjectRecoveryInput& in) const;
    double rateLevyForPeril(const ProjectRecoveryInput& in) const;
    double rateLoadingForTerm(const ProjectRecoveryInput& in) const;
    double rateBrokerage(const ProjectRecoveryInput& in) const;
    double rateReserve(const ProjectRecoveryInput& in) const;
    double rateReserveByAge(const ProjectRecoveryInput& in) const;
    double rateLoadingByAge(const ProjectRecoveryInput& in) const;
    double rateCommissionForPeril(const ProjectRecoveryInput& in) const;
    std::vector<std::string> validate(const ProjectRecoveryInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
