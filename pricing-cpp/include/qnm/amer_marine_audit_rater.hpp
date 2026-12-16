// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer marine audit inputs as supplied by the quoting front ends.
struct AmerMarineAuditInput {
    std::string audit_no{};
    std::string marine_ref{};
    int quantity{};
    std::string created_ts{};
    int priority{};
    double net_amount{};
    bool cancelled_flag{};
    std::string vessel_name{};
    std::string currency_code{};
    std::string remarks{};
    double gross_amount{};
    std::string created_by{};
    std::string cargo_class{};
    std::string status_code{};
};

/// AmerMarineAuditRater reconciles amer marine audit for the quarter-end accrual.
class AmerMarineAuditRater {
public:
    explicit AmerMarineAuditRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerMarineAuditInput& in) const;
    double rateLevyForTerm(const AmerMarineAuditInput& in) const;
    double rateCommission(const AmerMarineAuditInput& in) const;
    double rateSurchargeForPeril(const AmerMarineAuditInput& in) const;
    double rateExcessByRoute(const AmerMarineAuditInput& in) const;
    double rateSurchargeByRoute(const AmerMarineAuditInput& in) const;
    double rateLoadingByRoute(const AmerMarineAuditInput& in) const;
    double rateExcess(const AmerMarineAuditInput& in) const;
    double rateBrokerage(const AmerMarineAuditInput& in) const;
    double rateReserveByAge(const AmerMarineAuditInput& in) const;
    double rateBrokerageByAge(const AmerMarineAuditInput& in) const;
    double rateCommissionByAge(const AmerMarineAuditInput& in) const;
    std::vector<std::string> validate(const AmerMarineAuditInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
