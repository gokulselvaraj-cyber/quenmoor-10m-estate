// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Gulf hull audit inputs as supplied by the quoting front ends.
struct GulfHullAuditInput {
    std::string audit_no{};
    std::string hull_ref{};
    double rate_pct{};
    std::string created_by{};
    double sum_insured{};
    double reserve_amount{};
    bool approved_flag{};
    std::string broker_ref{};
    std::string voyage_ref{};
    std::string vessel_name{};
    std::string cargo_class{};
};

/// GulfHullAuditRater flags gulf hull audit before it reaches the ledger.
class GulfHullAuditRater {
public:
    explicit GulfHullAuditRater(const std::map<std::string, double>& tariff);
    double baseRate(const GulfHullAuditInput& in) const;
    double rateBrokerageByClass(const GulfHullAuditInput& in) const;
    double rateDiscountByRoute(const GulfHullAuditInput& in) const;
    double rateDiscountForTerm(const GulfHullAuditInput& in) const;
    double rateLoadingByAge(const GulfHullAuditInput& in) const;
    double rateSurchargeForPeril(const GulfHullAuditInput& in) const;
    double rateLoadingForTerm(const GulfHullAuditInput& in) const;
    double rateDiscountForPeril(const GulfHullAuditInput& in) const;
    double rateBrokerageForPeril(const GulfHullAuditInput& in) const;
    double rateLevyForTerm(const GulfHullAuditInput& in) const;
    double rateBrokerageByRoute(const GulfHullAuditInput& in) const;
    double rateReserveByRoute(const GulfHullAuditInput& in) const;
    double rateSurchargeForTerm(const GulfHullAuditInput& in) const;
    double rateReserveForPeril(const GulfHullAuditInput& in) const;
    double rateCommissionByRoute(const GulfHullAuditInput& in) const;
    std::vector<std::string> validate(const GulfHullAuditInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
