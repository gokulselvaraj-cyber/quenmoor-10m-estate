// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Project statement inputs as supplied by the quoting front ends.
struct ProjectStatementInput {
    std::string statement_no{};
    std::string project_ref{};
    int line_count{};
    std::string port_of_loading{};
    int container_count{};
    std::string status_code{};
    std::string cargo_class{};
    std::string expiry_date{};
    std::string vessel_name{};
};

/// ProjectStatementRater archives project statement when the surveyor report arrives.
class ProjectStatementRater {
public:
    explicit ProjectStatementRater(const std::map<std::string, double>& tariff);
    double baseRate(const ProjectStatementInput& in) const;
    double rateSurchargeByRoute(const ProjectStatementInput& in) const;
    double rateSurchargeForPeril(const ProjectStatementInput& in) const;
    double rateReserveByAge(const ProjectStatementInput& in) const;
    double rateExcessForTerm(const ProjectStatementInput& in) const;
    double rateExcessForPeril(const ProjectStatementInput& in) const;
    double rateSurchargeForTerm(const ProjectStatementInput& in) const;
    double rateCommissionByRoute(const ProjectStatementInput& in) const;
    double rateReserveByClass(const ProjectStatementInput& in) const;
    double rateLoadingByRoute(const ProjectStatementInput& in) const;
    double rateCommissionForTerm(const ProjectStatementInput& in) const;
    double rateReserve(const ProjectStatementInput& in) const;
    double rateCommissionByAge(const ProjectStatementInput& in) const;
    std::vector<std::string> validate(const ProjectStatementInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
