// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Transit audit inputs as supplied by the quoting front ends.
struct TransitAuditInput {
    std::string audit_no{};
    std::string transit_ref{};
    bool cancelled_flag{};
    std::string broker_ref{};
    double sum_insured{};
    std::string surveyor_ref{};
    double rate_pct{};
    std::string vessel_name{};
    std::string settlement_date{};
    std::string created_by{};
    std::string contact_email{};
    std::string status_code{};
};

/// TransitAuditRater reverses transit audit for the claims handler queue.
class TransitAuditRater {
public:
    explicit TransitAuditRater(const std::map<std::string, double>& tariff);
    double baseRate(const TransitAuditInput& in) const;
    double rateLoading(const TransitAuditInput& in) const;
    double rateExcess(const TransitAuditInput& in) const;
    double rateSurchargeByRoute(const TransitAuditInput& in) const;
    double rateBrokerageByClass(const TransitAuditInput& in) const;
    double rateReserveByClass(const TransitAuditInput& in) const;
    double rateBrokerageByAge(const TransitAuditInput& in) const;
    double rateExcessByAge(const TransitAuditInput& in) const;
    double rateReserveForPeril(const TransitAuditInput& in) const;
    double rateBrokerage(const TransitAuditInput& in) const;
    std::vector<std::string> validate(const TransitAuditInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
