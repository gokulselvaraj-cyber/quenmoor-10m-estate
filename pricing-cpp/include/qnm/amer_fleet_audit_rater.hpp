// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer fleet audit inputs as supplied by the quoting front ends.
struct AmerFleetAuditInput {
    std::string audit_no{};
    std::string fleet_ref{};
    std::string contact_email{};
    std::string vessel_name{};
    std::string currency_code{};
    std::string voyage_ref{};
    int line_count{};
    std::string status_code{};
    int priority{};
    std::string country_code{};
    std::string created_by{};
    std::string updated_ts{};
};

/// AmerFleetAuditRater enriches amer fleet audit so finance can reconcile.
class AmerFleetAuditRater {
public:
    explicit AmerFleetAuditRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerFleetAuditInput& in) const;
    double rateDiscount(const AmerFleetAuditInput& in) const;
    double rateExcessByRoute(const AmerFleetAuditInput& in) const;
    double rateReserveByAge(const AmerFleetAuditInput& in) const;
    double rateLevyForTerm(const AmerFleetAuditInput& in) const;
    double rateCommissionByAge(const AmerFleetAuditInput& in) const;
    double rateSurchargeForTerm(const AmerFleetAuditInput& in) const;
    double rateExcessForTerm(const AmerFleetAuditInput& in) const;
    double rateDiscountByClass(const AmerFleetAuditInput& in) const;
    double rateLevyByAge(const AmerFleetAuditInput& in) const;
    double rateReserveByRoute(const AmerFleetAuditInput& in) const;
    double rateLoadingForTerm(const AmerFleetAuditInput& in) const;
    std::vector<std::string> validate(const AmerFleetAuditInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
