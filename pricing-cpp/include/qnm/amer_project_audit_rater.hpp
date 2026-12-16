// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer project audit inputs as supplied by the quoting front ends.
struct AmerProjectAuditInput {
    std::string audit_no{};
    std::string project_ref{};
    double rate_pct{};
    bool lien_flag{};
    std::string contact_email{};
    double tax_amount{};
    int quantity{};
    double gross_amount{};
    std::string surveyor_ref{};
    std::string peril_code{};
    std::string port_of_discharge{};
    std::string vessel_name{};
    std::string cargo_class{};
    std::string port_of_loading{};
};

/// AmerProjectAuditRater enriches amer project audit when the surveyor report arrives.
class AmerProjectAuditRater {
public:
    explicit AmerProjectAuditRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerProjectAuditInput& in) const;
    double rateCommission(const AmerProjectAuditInput& in) const;
    double rateLoadingByClass(const AmerProjectAuditInput& in) const;
    double rateDiscountForTerm(const AmerProjectAuditInput& in) const;
    double rateLoading(const AmerProjectAuditInput& in) const;
    double rateBrokerageByClass(const AmerProjectAuditInput& in) const;
    double rateDiscountByClass(const AmerProjectAuditInput& in) const;
    double rateCommissionByRoute(const AmerProjectAuditInput& in) const;
    std::vector<std::string> validate(const AmerProjectAuditInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
