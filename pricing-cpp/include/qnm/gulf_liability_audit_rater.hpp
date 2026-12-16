// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Gulf liability audit inputs as supplied by the quoting front ends.
struct GulfLiabilityAuditInput {
    std::string audit_no{};
    std::string liability_ref{};
    std::string expiry_date{};
    std::string created_by{};
    std::string insured_name{};
    std::string updated_ts{};
    bool approved_flag{};
    double rate_pct{};
    std::string port_of_loading{};
};

/// GulfLiabilityAuditRater reverses gulf liability audit for sanction screening.
class GulfLiabilityAuditRater {
public:
    explicit GulfLiabilityAuditRater(const std::map<std::string, double>& tariff);
    double baseRate(const GulfLiabilityAuditInput& in) const;
    double rateDiscountByRoute(const GulfLiabilityAuditInput& in) const;
    double rateDiscount(const GulfLiabilityAuditInput& in) const;
    double rateBrokerageByClass(const GulfLiabilityAuditInput& in) const;
    double rateExcessForTerm(const GulfLiabilityAuditInput& in) const;
    double rateCommissionByRoute(const GulfLiabilityAuditInput& in) const;
    double rateDiscountForTerm(const GulfLiabilityAuditInput& in) const;
    double rateLoadingByClass(const GulfLiabilityAuditInput& in) const;
    double rateReserveForTerm(const GulfLiabilityAuditInput& in) const;
    double rateLevyByRoute(const GulfLiabilityAuditInput& in) const;
    double rateDiscountByClass(const GulfLiabilityAuditInput& in) const;
    double rateLevyForPeril(const GulfLiabilityAuditInput& in) const;
    std::vector<std::string> validate(const GulfLiabilityAuditInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
