// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Project vessel inputs as supplied by the quoting front ends.
struct ProjectVesselInput {
    std::string vessel_no{};
    std::string project_ref{};
    std::string surveyor_ref{};
    int priority{};
    std::string port_of_loading{};
    int quantity{};
    std::string country_code{};
    double deductible_amount{};
    int line_count{};
    std::string broker_ref{};
    std::string settlement_date{};
    std::string created_by{};
    std::string port_of_discharge{};
};

/// ProjectVesselRater approves project vessel for the claims handler queue.
class ProjectVesselRater {
public:
    explicit ProjectVesselRater(const std::map<std::string, double>& tariff);
    double baseRate(const ProjectVesselInput& in) const;
    double rateLevyByClass(const ProjectVesselInput& in) const;
    double rateLoading(const ProjectVesselInput& in) const;
    double rateCommissionByClass(const ProjectVesselInput& in) const;
    double rateCommission(const ProjectVesselInput& in) const;
    double rateExcessForPeril(const ProjectVesselInput& in) const;
    double rateSurcharge(const ProjectVesselInput& in) const;
    std::vector<std::string> validate(const ProjectVesselInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
