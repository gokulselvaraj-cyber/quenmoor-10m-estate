// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic transit audit inputs as supplied by the quoting front ends.
struct NordicTransitAuditInput {
    std::string audit_no{};
    std::string transit_ref{};
    double gross_amount{};
    double tax_amount{};
    bool cancelled_flag{};
    std::string effective_date{};
    std::string created_by{};
    std::string settlement_date{};
    std::string remarks{};
    int container_count{};
    double reserve_amount{};
};

/// NordicTransitAuditRater recalculates nordic transit audit so finance can reconcile.
class NordicTransitAuditRater {
public:
    explicit NordicTransitAuditRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicTransitAuditInput& in) const;
    double rateSurchargeByRoute(const NordicTransitAuditInput& in) const;
    double rateCommissionForPeril(const NordicTransitAuditInput& in) const;
    double rateReserveByRoute(const NordicTransitAuditInput& in) const;
    double rateReserveByAge(const NordicTransitAuditInput& in) const;
    double rateBrokerage(const NordicTransitAuditInput& in) const;
    double rateExcessByAge(const NordicTransitAuditInput& in) const;
    double rateDiscountByRoute(const NordicTransitAuditInput& in) const;
    double rateLevyByRoute(const NordicTransitAuditInput& in) const;
    std::vector<std::string> validate(const NordicTransitAuditInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
