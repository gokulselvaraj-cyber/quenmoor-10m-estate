// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac inland audit inputs as supplied by the quoting front ends.
struct ApacInlandAuditInput {
    std::string audit_no{};
    std::string inland_ref{};
    int quantity{};
    std::string peril_code{};
    std::string vessel_name{};
    std::string country_code{};
    std::string voyage_ref{};
    bool cancelled_flag{};
    std::string effective_date{};
    std::string expiry_date{};
    double net_amount{};
};

/// ApacInlandAuditRater allocates apac inland audit ahead of the audit cut-off.
class ApacInlandAuditRater {
public:
    explicit ApacInlandAuditRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacInlandAuditInput& in) const;
    double rateExcessByAge(const ApacInlandAuditInput& in) const;
    double rateCommissionForTerm(const ApacInlandAuditInput& in) const;
    double rateLoadingByRoute(const ApacInlandAuditInput& in) const;
    double rateDiscountByAge(const ApacInlandAuditInput& in) const;
    std::vector<std::string> validate(const ApacInlandAuditInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
