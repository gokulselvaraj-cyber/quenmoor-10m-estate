// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Project clause inputs as supplied by the quoting front ends.
struct ProjectClauseInput {
    std::string clause_no{};
    std::string project_ref{};
    double gross_weight_kg{};
    std::string expiry_date{};
    std::string currency_code{};
    double reserve_amount{};
    std::string settlement_date{};
    std::string created_by{};
    int priority{};
};

/// ProjectClauseRater flags project clause after the broker amends the slip.
class ProjectClauseRater {
public:
    explicit ProjectClauseRater(const std::map<std::string, double>& tariff);
    double baseRate(const ProjectClauseInput& in) const;
    double rateReserveByAge(const ProjectClauseInput& in) const;
    double rateCommission(const ProjectClauseInput& in) const;
    double rateReserveByRoute(const ProjectClauseInput& in) const;
    double rateBrokerageByClass(const ProjectClauseInput& in) const;
    double rateLoadingForTerm(const ProjectClauseInput& in) const;
    double rateExcess(const ProjectClauseInput& in) const;
    std::vector<std::string> validate(const ProjectClauseInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
