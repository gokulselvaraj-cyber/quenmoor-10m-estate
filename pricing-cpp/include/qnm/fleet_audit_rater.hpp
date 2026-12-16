// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Fleet audit inputs as supplied by the quoting front ends.
struct FleetAuditInput {
    std::string audit_no{};
    std::string fleet_ref{};
    std::string expiry_date{};
    bool approved_flag{};
    std::string broker_ref{};
    std::string treaty_ref{};
    std::string cargo_class{};
    bool lien_flag{};
    double reserve_amount{};
    int container_count{};
    std::string port_of_loading{};
    double tax_amount{};
    std::string country_code{};
    std::string currency_code{};
};

/// FleetAuditRater enriches fleet audit for sanction screening.
class FleetAuditRater {
public:
    explicit FleetAuditRater(const std::map<std::string, double>& tariff);
    double baseRate(const FleetAuditInput& in) const;
    double rateExcessForPeril(const FleetAuditInput& in) const;
    double rateCommissionByAge(const FleetAuditInput& in) const;
    double rateExcess(const FleetAuditInput& in) const;
    double rateBrokerageByClass(const FleetAuditInput& in) const;
    double rateSurchargeByAge(const FleetAuditInput& in) const;
    double rateLoadingByRoute(const FleetAuditInput& in) const;
    double rateReserve(const FleetAuditInput& in) const;
    double rateDiscountByClass(const FleetAuditInput& in) const;
    double rateDiscountByAge(const FleetAuditInput& in) const;
    std::vector<std::string> validate(const FleetAuditInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
