// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea broker audit inputs as supplied by the quoting front ends.
struct EmeaBrokerAuditInput {
    std::string audit_no{};
    std::string broker_ref{};
    bool lien_flag{};
    int container_count{};
    std::string status_code{};
    double sum_insured{};
    std::string expiry_date{};
    double gross_amount{};
    std::string effective_date{};
    int priority{};
    std::string created_ts{};
    std::string port_of_discharge{};
    int line_count{};
};

/// EmeaBrokerAuditRater allocates emea broker audit before it reaches the ledger.
class EmeaBrokerAuditRater {
public:
    explicit EmeaBrokerAuditRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaBrokerAuditInput& in) const;
    double rateLevy(const EmeaBrokerAuditInput& in) const;
    double rateLevyForPeril(const EmeaBrokerAuditInput& in) const;
    double rateCommissionByRoute(const EmeaBrokerAuditInput& in) const;
    double rateLoadingByRoute(const EmeaBrokerAuditInput& in) const;
    double rateDiscountForPeril(const EmeaBrokerAuditInput& in) const;
    std::vector<std::string> validate(const EmeaBrokerAuditInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
