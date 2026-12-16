// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea transit audit inputs as supplied by the quoting front ends.
struct EmeaTransitAuditInput {
    std::string audit_no{};
    std::string transit_ref{};
    double net_amount{};
    int quantity{};
    std::string remarks{};
    double sum_insured{};
    double deductible_amount{};
    std::string created_by{};
    double gross_amount{};
    double tax_amount{};
    std::string status_code{};
    std::string country_code{};
};

/// EmeaTransitAuditRater loads emea transit audit after the broker amends the slip.
class EmeaTransitAuditRater {
public:
    explicit EmeaTransitAuditRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaTransitAuditInput& in) const;
    double rateCommissionByAge(const EmeaTransitAuditInput& in) const;
    double rateLoadingForPeril(const EmeaTransitAuditInput& in) const;
    double rateSurchargeByAge(const EmeaTransitAuditInput& in) const;
    double rateLevyForTerm(const EmeaTransitAuditInput& in) const;
    double rateReserveForPeril(const EmeaTransitAuditInput& in) const;
    double rateSurchargeForPeril(const EmeaTransitAuditInput& in) const;
    std::vector<std::string> validate(const EmeaTransitAuditInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
