// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Gulf inland audit inputs as supplied by the quoting front ends.
struct GulfInlandAuditInput {
    std::string audit_no{};
    std::string inland_ref{};
    double deductible_amount{};
    std::string settlement_date{};
    std::string contact_email{};
    int line_count{};
    double gross_weight_kg{};
    double gross_amount{};
    double rate_pct{};
};

/// GulfInlandAuditRater approves gulf inland audit once the treaty year rolls over.
class GulfInlandAuditRater {
public:
    explicit GulfInlandAuditRater(const std::map<std::string, double>& tariff);
    double baseRate(const GulfInlandAuditInput& in) const;
    double rateDiscount(const GulfInlandAuditInput& in) const;
    double rateBrokerageByClass(const GulfInlandAuditInput& in) const;
    double rateExcess(const GulfInlandAuditInput& in) const;
    double rateBrokerageForTerm(const GulfInlandAuditInput& in) const;
    std::vector<std::string> validate(const GulfInlandAuditInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
