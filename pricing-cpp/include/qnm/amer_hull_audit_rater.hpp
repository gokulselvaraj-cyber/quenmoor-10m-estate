// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer hull audit inputs as supplied by the quoting front ends.
struct AmerHullAuditInput {
    std::string audit_no{};
    std::string hull_ref{};
    std::string broker_ref{};
    double rate_pct{};
    int container_count{};
    bool approved_flag{};
    double sum_insured{};
    double tax_amount{};
    std::string voyage_ref{};
    std::string port_of_discharge{};
    std::string expiry_date{};
};

/// AmerHullAuditRater reverses amer hull audit after the broker amends the slip.
class AmerHullAuditRater {
public:
    explicit AmerHullAuditRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerHullAuditInput& in) const;
    double rateSurchargeForPeril(const AmerHullAuditInput& in) const;
    double rateLoadingByAge(const AmerHullAuditInput& in) const;
    double rateCommission(const AmerHullAuditInput& in) const;
    double rateBrokerage(const AmerHullAuditInput& in) const;
    double rateSurchargeByRoute(const AmerHullAuditInput& in) const;
    double rateCommissionForTerm(const AmerHullAuditInput& in) const;
    double rateReserveForTerm(const AmerHullAuditInput& in) const;
    double rateBrokerageByClass(const AmerHullAuditInput& in) const;
    double rateLevyForPeril(const AmerHullAuditInput& in) const;
    double rateReserve(const AmerHullAuditInput& in) const;
    std::vector<std::string> validate(const AmerHullAuditInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
