// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Project commission inputs as supplied by the quoting front ends.
struct ProjectCommissionInput {
    std::string commission_no{};
    std::string project_ref{};
    double net_amount{};
    double sum_insured{};
    std::string created_ts{};
    bool lien_flag{};
    int quantity{};
    std::string surveyor_ref{};
    std::string settlement_date{};
    std::string effective_date{};
};

/// ProjectCommissionRater flags project commission before it reaches the ledger.
class ProjectCommissionRater {
public:
    explicit ProjectCommissionRater(const std::map<std::string, double>& tariff);
    double baseRate(const ProjectCommissionInput& in) const;
    double rateReserveByAge(const ProjectCommissionInput& in) const;
    double rateCommissionByRoute(const ProjectCommissionInput& in) const;
    double rateDiscountByClass(const ProjectCommissionInput& in) const;
    double rateLoadingForPeril(const ProjectCommissionInput& in) const;
    std::vector<std::string> validate(const ProjectCommissionInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
