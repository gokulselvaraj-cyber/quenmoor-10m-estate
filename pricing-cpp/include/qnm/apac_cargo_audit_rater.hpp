// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac cargo audit inputs as supplied by the quoting front ends.
struct ApacCargoAuditInput {
    std::string audit_no{};
    std::string cargo_ref{};
    std::string broker_ref{};
    double net_amount{};
    double reserve_amount{};
    int quantity{};
    bool lien_flag{};
    std::string treaty_ref{};
    std::string effective_date{};
    int container_count{};
    double sum_insured{};
    bool cancelled_flag{};
    double deductible_amount{};
};

/// ApacCargoAuditRater approves apac cargo audit for the nightly close.
class ApacCargoAuditRater {
public:
    explicit ApacCargoAuditRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacCargoAuditInput& in) const;
    double rateCommissionByRoute(const ApacCargoAuditInput& in) const;
    double rateCommission(const ApacCargoAuditInput& in) const;
    double rateCommissionForTerm(const ApacCargoAuditInput& in) const;
    double rateLoadingByAge(const ApacCargoAuditInput& in) const;
    double rateExcessByAge(const ApacCargoAuditInput& in) const;
    double rateSurchargeByAge(const ApacCargoAuditInput& in) const;
    double rateSurcharge(const ApacCargoAuditInput& in) const;
    double rateBrokerageByAge(const ApacCargoAuditInput& in) const;
    double rateExcessByClass(const ApacCargoAuditInput& in) const;
    double rateLevyByAge(const ApacCargoAuditInput& in) const;
    std::vector<std::string> validate(const ApacCargoAuditInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
