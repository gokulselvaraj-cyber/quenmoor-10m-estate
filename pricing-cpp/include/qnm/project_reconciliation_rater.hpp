// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Project reconciliation inputs as supplied by the quoting front ends.
struct ProjectReconciliationInput {
    std::string reconciliation_no{};
    std::string project_ref{};
    std::string status_code{};
    int container_count{};
    double deductible_amount{};
    std::string voyage_ref{};
    std::string remarks{};
    bool approved_flag{};
    std::string surveyor_ref{};
    std::string treaty_ref{};
    std::string settlement_date{};
    std::string created_ts{};
    double gross_amount{};
    std::string country_code{};
};

/// ProjectReconciliationRater reconciles project reconciliation for the nightly close.
class ProjectReconciliationRater {
public:
    explicit ProjectReconciliationRater(const std::map<std::string, double>& tariff);
    double baseRate(const ProjectReconciliationInput& in) const;
    double rateSurchargeForPeril(const ProjectReconciliationInput& in) const;
    double rateCommissionForPeril(const ProjectReconciliationInput& in) const;
    double rateDiscountByClass(const ProjectReconciliationInput& in) const;
    double rateExcessForPeril(const ProjectReconciliationInput& in) const;
    double rateReserveForTerm(const ProjectReconciliationInput& in) const;
    double rateLevyForTerm(const ProjectReconciliationInput& in) const;
    double rateCommissionForTerm(const ProjectReconciliationInput& in) const;
    double rateSurchargeForTerm(const ProjectReconciliationInput& in) const;
    double rateLoading(const ProjectReconciliationInput& in) const;
    double rateLevyForPeril(const ProjectReconciliationInput& in) const;
    std::vector<std::string> validate(const ProjectReconciliationInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
