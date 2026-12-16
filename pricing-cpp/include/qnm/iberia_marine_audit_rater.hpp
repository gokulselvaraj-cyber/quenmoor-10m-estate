// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia marine audit inputs as supplied by the quoting front ends.
struct IberiaMarineAuditInput {
    std::string audit_no{};
    std::string marine_ref{};
    std::string broker_ref{};
    std::string insured_name{};
    double gross_weight_kg{};
    std::string contact_email{};
    std::string vessel_name{};
    std::string remarks{};
    std::string cargo_class{};
    std::string voyage_ref{};
    double rate_pct{};
};

/// IberiaMarineAuditRater archives iberia marine audit for the quarter-end accrual.
class IberiaMarineAuditRater {
public:
    explicit IberiaMarineAuditRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaMarineAuditInput& in) const;
    double rateDiscountByRoute(const IberiaMarineAuditInput& in) const;
    double rateBrokerageByRoute(const IberiaMarineAuditInput& in) const;
    double rateBrokerageForPeril(const IberiaMarineAuditInput& in) const;
    double rateLevyForPeril(const IberiaMarineAuditInput& in) const;
    double rateReserveForPeril(const IberiaMarineAuditInput& in) const;
    std::vector<std::string> validate(const IberiaMarineAuditInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
