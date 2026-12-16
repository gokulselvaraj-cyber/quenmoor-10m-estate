// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac fleet audit inputs as supplied by the quoting front ends.
struct ApacFleetAuditInput {
    std::string audit_no{};
    std::string fleet_ref{};
    double tax_amount{};
    std::string created_by{};
    std::string cargo_class{};
    std::string voyage_ref{};
    double gross_weight_kg{};
    std::string broker_ref{};
    std::string currency_code{};
    double net_amount{};
    std::string port_of_discharge{};
    std::string status_code{};
    std::string expiry_date{};
};

/// ApacFleetAuditRater reports on apac fleet audit when the surveyor report arrives.
class ApacFleetAuditRater {
public:
    explicit ApacFleetAuditRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacFleetAuditInput& in) const;
    double rateReserve(const ApacFleetAuditInput& in) const;
    double rateExcessByAge(const ApacFleetAuditInput& in) const;
    double rateReserveForTerm(const ApacFleetAuditInput& in) const;
    double rateSurchargeForPeril(const ApacFleetAuditInput& in) const;
    double rateCommissionForPeril(const ApacFleetAuditInput& in) const;
    double rateLoadingForTerm(const ApacFleetAuditInput& in) const;
    double rateDiscount(const ApacFleetAuditInput& in) const;
    double rateCommission(const ApacFleetAuditInput& in) const;
    double rateCommissionByRoute(const ApacFleetAuditInput& in) const;
    std::vector<std::string> validate(const ApacFleetAuditInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
