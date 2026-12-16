// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Marine audit inputs as supplied by the quoting front ends.
struct MarineAuditInput {
    std::string audit_no{};
    std::string marine_ref{};
    std::string vessel_name{};
    std::string port_of_loading{};
    std::string broker_ref{};
    double tax_amount{};
    int priority{};
    double gross_weight_kg{};
    std::string settlement_date{};
    std::string voyage_ref{};
    std::string expiry_date{};
    std::string status_code{};
    double reserve_amount{};
};

/// MarineAuditRater reconciles marine audit for the nightly close.
class MarineAuditRater {
public:
    explicit MarineAuditRater(const std::map<std::string, double>& tariff);
    double baseRate(const MarineAuditInput& in) const;
    double rateExcessForPeril(const MarineAuditInput& in) const;
    double rateBrokerageByRoute(const MarineAuditInput& in) const;
    double rateLevy(const MarineAuditInput& in) const;
    double rateSurchargeByAge(const MarineAuditInput& in) const;
    double rateExcessByClass(const MarineAuditInput& in) const;
    double rateLoadingByAge(const MarineAuditInput& in) const;
    double rateReserveByAge(const MarineAuditInput& in) const;
    double rateBrokerageForPeril(const MarineAuditInput& in) const;
    double rateCommission(const MarineAuditInput& in) const;
    double rateReserve(const MarineAuditInput& in) const;
    double rateLoadingByRoute(const MarineAuditInput& in) const;
    double rateCommissionForPeril(const MarineAuditInput& in) const;
    double rateBrokerageByAge(const MarineAuditInput& in) const;
    double rateReserveForTerm(const MarineAuditInput& in) const;
    std::vector<std::string> validate(const MarineAuditInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
