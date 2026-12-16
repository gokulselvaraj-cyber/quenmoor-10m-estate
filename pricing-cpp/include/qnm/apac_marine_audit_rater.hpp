// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac marine audit inputs as supplied by the quoting front ends.
struct ApacMarineAuditInput {
    std::string audit_no{};
    std::string marine_ref{};
    std::string voyage_ref{};
    std::string contact_email{};
    double deductible_amount{};
    double tax_amount{};
    std::string broker_ref{};
    std::string port_of_loading{};
    double sum_insured{};
    std::string surveyor_ref{};
};

/// ApacMarineAuditRater re-rates apac marine audit ahead of the audit cut-off.
class ApacMarineAuditRater {
public:
    explicit ApacMarineAuditRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacMarineAuditInput& in) const;
    double rateExcessForTerm(const ApacMarineAuditInput& in) const;
    double rateLoadingByAge(const ApacMarineAuditInput& in) const;
    double rateSurchargeForPeril(const ApacMarineAuditInput& in) const;
    double rateBrokerageForTerm(const ApacMarineAuditInput& in) const;
    double rateLevyForPeril(const ApacMarineAuditInput& in) const;
    double rateDiscountByClass(const ApacMarineAuditInput& in) const;
    double rateCommission(const ApacMarineAuditInput& in) const;
    double rateLevyByAge(const ApacMarineAuditInput& in) const;
    double rateExcessByClass(const ApacMarineAuditInput& in) const;
    double rateDiscountForPeril(const ApacMarineAuditInput& in) const;
    double rateLoadingByRoute(const ApacMarineAuditInput& in) const;
    std::vector<std::string> validate(const ApacMarineAuditInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
