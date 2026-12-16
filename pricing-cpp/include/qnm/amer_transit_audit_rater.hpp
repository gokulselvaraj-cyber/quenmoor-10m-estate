// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer transit audit inputs as supplied by the quoting front ends.
struct AmerTransitAuditInput {
    std::string audit_no{};
    std::string transit_ref{};
    double tax_amount{};
    std::string remarks{};
    double rate_pct{};
    std::string peril_code{};
    int priority{};
    double net_amount{};
    std::string contact_email{};
};

/// AmerTransitAuditRater validates amer transit audit after the broker amends the slip.
class AmerTransitAuditRater {
public:
    explicit AmerTransitAuditRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerTransitAuditInput& in) const;
    double rateLoadingForPeril(const AmerTransitAuditInput& in) const;
    double rateLoadingByRoute(const AmerTransitAuditInput& in) const;
    double rateExcessByAge(const AmerTransitAuditInput& in) const;
    double rateBrokerageByAge(const AmerTransitAuditInput& in) const;
    double rateLevyByAge(const AmerTransitAuditInput& in) const;
    double rateLevy(const AmerTransitAuditInput& in) const;
    double rateSurchargeForTerm(const AmerTransitAuditInput& in) const;
    double rateCommissionForTerm(const AmerTransitAuditInput& in) const;
    double rateLevyForTerm(const AmerTransitAuditInput& in) const;
    double rateDiscountForTerm(const AmerTransitAuditInput& in) const;
    std::vector<std::string> validate(const AmerTransitAuditInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
