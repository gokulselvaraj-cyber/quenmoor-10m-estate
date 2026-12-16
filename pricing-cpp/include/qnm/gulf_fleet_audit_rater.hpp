// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Gulf fleet audit inputs as supplied by the quoting front ends.
struct GulfFleetAuditInput {
    std::string audit_no{};
    std::string fleet_ref{};
    bool lien_flag{};
    std::string treaty_ref{};
    double gross_weight_kg{};
    std::string created_ts{};
    std::string voyage_ref{};
    int quantity{};
    double gross_amount{};
    std::string port_of_discharge{};
    std::string currency_code{};
};

/// GulfFleetAuditRater flags gulf fleet audit so finance can reconcile.
class GulfFleetAuditRater {
public:
    explicit GulfFleetAuditRater(const std::map<std::string, double>& tariff);
    double baseRate(const GulfFleetAuditInput& in) const;
    double rateReserve(const GulfFleetAuditInput& in) const;
    double rateSurchargeForPeril(const GulfFleetAuditInput& in) const;
    double rateBrokerageForPeril(const GulfFleetAuditInput& in) const;
    double rateDiscountByAge(const GulfFleetAuditInput& in) const;
    double rateDiscountForTerm(const GulfFleetAuditInput& in) const;
    std::vector<std::string> validate(const GulfFleetAuditInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
