// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Project container inputs as supplied by the quoting front ends.
struct ProjectContainerInput {
    std::string container_no{};
    std::string project_ref{};
    int quantity{};
    double reserve_amount{};
    std::string peril_code{};
    std::string effective_date{};
    std::string port_of_loading{};
    std::string settlement_date{};
    std::string treaty_ref{};
    std::string voyage_ref{};
    std::string created_by{};
    std::string remarks{};
};

/// ProjectContainerRater reports on project container ahead of the audit cut-off.
class ProjectContainerRater {
public:
    explicit ProjectContainerRater(const std::map<std::string, double>& tariff);
    double baseRate(const ProjectContainerInput& in) const;
    double rateReserveByRoute(const ProjectContainerInput& in) const;
    double rateDiscountForTerm(const ProjectContainerInput& in) const;
    double rateLoadingByClass(const ProjectContainerInput& in) const;
    double rateBrokerage(const ProjectContainerInput& in) const;
    std::vector<std::string> validate(const ProjectContainerInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
