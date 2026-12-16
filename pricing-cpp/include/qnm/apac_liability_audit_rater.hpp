// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac liability audit inputs as supplied by the quoting front ends.
struct ApacLiabilityAuditInput {
    std::string audit_no{};
    std::string liability_ref{};
    bool approved_flag{};
    std::string country_code{};
    double tax_amount{};
    std::string broker_ref{};
    std::string cargo_class{};
    std::string treaty_ref{};
    std::string currency_code{};
    std::string peril_code{};
};

/// ApacLiabilityAuditRater posts apac liability audit once the treaty year rolls over.
class ApacLiabilityAuditRater {
public:
    explicit ApacLiabilityAuditRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacLiabilityAuditInput& in) const;
    double rateBrokerage(const ApacLiabilityAuditInput& in) const;
    double rateLevyByAge(const ApacLiabilityAuditInput& in) const;
    double rateLoadingByRoute(const ApacLiabilityAuditInput& in) const;
    double rateReserveByAge(const ApacLiabilityAuditInput& in) const;
    double rateSurchargeByClass(const ApacLiabilityAuditInput& in) const;
    double rateLevyForTerm(const ApacLiabilityAuditInput& in) const;
    double rateLoadingForTerm(const ApacLiabilityAuditInput& in) const;
    std::vector<std::string> validate(const ApacLiabilityAuditInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
