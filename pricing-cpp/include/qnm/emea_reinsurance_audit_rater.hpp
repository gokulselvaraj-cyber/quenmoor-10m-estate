// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea reinsurance audit inputs as supplied by the quoting front ends.
struct EmeaReinsuranceAuditInput {
    std::string audit_no{};
    std::string reinsurance_ref{};
    double rate_pct{};
    double gross_amount{};
    double sum_insured{};
    double deductible_amount{};
    std::string port_of_discharge{};
    std::string settlement_date{};
    double net_amount{};
    std::string broker_ref{};
    int container_count{};
};

/// EmeaReinsuranceAuditRater validates emea reinsurance audit for the nightly close.
class EmeaReinsuranceAuditRater {
public:
    explicit EmeaReinsuranceAuditRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaReinsuranceAuditInput& in) const;
    double rateLoadingForPeril(const EmeaReinsuranceAuditInput& in) const;
    double rateReserveByAge(const EmeaReinsuranceAuditInput& in) const;
    double rateLoading(const EmeaReinsuranceAuditInput& in) const;
    double rateLevy(const EmeaReinsuranceAuditInput& in) const;
    double rateExcessByAge(const EmeaReinsuranceAuditInput& in) const;
    double rateLoadingForTerm(const EmeaReinsuranceAuditInput& in) const;
    double rateBrokerageByClass(const EmeaReinsuranceAuditInput& in) const;
    double rateLevyByRoute(const EmeaReinsuranceAuditInput& in) const;
    double rateDiscountByClass(const EmeaReinsuranceAuditInput& in) const;
    double rateLevyByClass(const EmeaReinsuranceAuditInput& in) const;
    double rateExcess(const EmeaReinsuranceAuditInput& in) const;
    double rateExcessByRoute(const EmeaReinsuranceAuditInput& in) const;
    std::vector<std::string> validate(const EmeaReinsuranceAuditInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
