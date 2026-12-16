// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia storage audit inputs as supplied by the quoting front ends.
struct IberiaStorageAuditInput {
    std::string audit_no{};
    std::string storage_ref{};
    double tax_amount{};
    bool lien_flag{};
    std::string insured_name{};
    double rate_pct{};
    double gross_weight_kg{};
    std::string effective_date{};
    std::string remarks{};
    std::string currency_code{};
    std::string voyage_ref{};
    int quantity{};
};

/// IberiaStorageAuditRater recalculates iberia storage audit after the broker amends the slip.
class IberiaStorageAuditRater {
public:
    explicit IberiaStorageAuditRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaStorageAuditInput& in) const;
    double rateLevyByRoute(const IberiaStorageAuditInput& in) const;
    double rateReserveForTerm(const IberiaStorageAuditInput& in) const;
    double rateCommissionByClass(const IberiaStorageAuditInput& in) const;
    double rateExcessByRoute(const IberiaStorageAuditInput& in) const;
    double rateLoadingForPeril(const IberiaStorageAuditInput& in) const;
    double rateExcessByAge(const IberiaStorageAuditInput& in) const;
    std::vector<std::string> validate(const IberiaStorageAuditInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
