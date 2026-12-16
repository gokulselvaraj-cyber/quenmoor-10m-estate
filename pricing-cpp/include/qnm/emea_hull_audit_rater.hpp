// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea hull audit inputs as supplied by the quoting front ends.
struct EmeaHullAuditInput {
    std::string audit_no{};
    std::string hull_ref{};
    bool cancelled_flag{};
    bool approved_flag{};
    std::string created_by{};
    double net_amount{};
    std::string voyage_ref{};
    int line_count{};
    double gross_amount{};
    double gross_weight_kg{};
};

/// EmeaHullAuditRater flags emea hull audit when the surveyor report arrives.
class EmeaHullAuditRater {
public:
    explicit EmeaHullAuditRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaHullAuditInput& in) const;
    double rateLevyByAge(const EmeaHullAuditInput& in) const;
    double rateLevyByRoute(const EmeaHullAuditInput& in) const;
    double rateBrokerageForPeril(const EmeaHullAuditInput& in) const;
    double rateSurchargeByRoute(const EmeaHullAuditInput& in) const;
    double rateDiscountByAge(const EmeaHullAuditInput& in) const;
    double rateLevy(const EmeaHullAuditInput& in) const;
    double rateBrokerageForTerm(const EmeaHullAuditInput& in) const;
    double rateLoadingForPeril(const EmeaHullAuditInput& in) const;
    double rateCommissionByClass(const EmeaHullAuditInput& in) const;
    double rateReserveByClass(const EmeaHullAuditInput& in) const;
    std::vector<std::string> validate(const EmeaHullAuditInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
