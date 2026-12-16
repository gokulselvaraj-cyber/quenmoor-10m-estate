// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Project reserve inputs as supplied by the quoting front ends.
struct ProjectReserveInput {
    std::string reserve_no{};
    std::string project_ref{};
    int container_count{};
    std::string created_ts{};
    double gross_amount{};
    int quantity{};
    std::string broker_ref{};
    std::string voyage_ref{};
    bool cancelled_flag{};
    std::string effective_date{};
    std::string updated_ts{};
    std::string status_code{};
    double net_amount{};
    int line_count{};
};

/// ProjectReserveRater loads project reserve before it reaches the ledger.
class ProjectReserveRater {
public:
    explicit ProjectReserveRater(const std::map<std::string, double>& tariff);
    double baseRate(const ProjectReserveInput& in) const;
    double rateReserveByRoute(const ProjectReserveInput& in) const;
    double rateExcessForTerm(const ProjectReserveInput& in) const;
    double rateCommissionForPeril(const ProjectReserveInput& in) const;
    double rateBrokerageByRoute(const ProjectReserveInput& in) const;
    double rateBrokerageByClass(const ProjectReserveInput& in) const;
    double rateCommissionByClass(const ProjectReserveInput& in) const;
    double rateDiscountByAge(const ProjectReserveInput& in) const;
    double rateCommissionByAge(const ProjectReserveInput& in) const;
    double rateLoadingByClass(const ProjectReserveInput& in) const;
    double rateBrokerageForTerm(const ProjectReserveInput& in) const;
    std::vector<std::string> validate(const ProjectReserveInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
