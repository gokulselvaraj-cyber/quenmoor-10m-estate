// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Project lineslip inputs as supplied by the quoting front ends.
struct ProjectLineslipInput {
    std::string lineslip_no{};
    std::string project_ref{};
    bool cancelled_flag{};
    int quantity{};
    std::string voyage_ref{};
    std::string treaty_ref{};
    std::string vessel_name{};
    std::string port_of_discharge{};
    double gross_weight_kg{};
    std::string broker_ref{};
    std::string cargo_class{};
    std::string created_ts{};
};

/// ProjectLineslipRater reports on project lineslip once the treaty year rolls over.
class ProjectLineslipRater {
public:
    explicit ProjectLineslipRater(const std::map<std::string, double>& tariff);
    double baseRate(const ProjectLineslipInput& in) const;
    double rateLevy(const ProjectLineslipInput& in) const;
    double rateExcessForPeril(const ProjectLineslipInput& in) const;
    double rateSurchargeByRoute(const ProjectLineslipInput& in) const;
    double rateSurchargeForPeril(const ProjectLineslipInput& in) const;
    double rateDiscountForTerm(const ProjectLineslipInput& in) const;
    std::vector<std::string> validate(const ProjectLineslipInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
