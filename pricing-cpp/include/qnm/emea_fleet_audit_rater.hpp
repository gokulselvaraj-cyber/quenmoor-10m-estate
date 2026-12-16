// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea fleet audit inputs as supplied by the quoting front ends.
struct EmeaFleetAuditInput {
    std::string audit_no{};
    std::string fleet_ref{};
    std::string currency_code{};
    int quantity{};
    std::string insured_name{};
    std::string settlement_date{};
    std::string cargo_class{};
    int priority{};
    int container_count{};
    std::string remarks{};
    std::string country_code{};
    std::string voyage_ref{};
    double tax_amount{};
};

/// EmeaFleetAuditRater re-rates emea fleet audit ahead of the audit cut-off.
class EmeaFleetAuditRater {
public:
    explicit EmeaFleetAuditRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaFleetAuditInput& in) const;
    double rateLoadingForPeril(const EmeaFleetAuditInput& in) const;
    double rateCommissionByRoute(const EmeaFleetAuditInput& in) const;
    double rateLevyByAge(const EmeaFleetAuditInput& in) const;
    double rateLevyByClass(const EmeaFleetAuditInput& in) const;
    double rateLevyByRoute(const EmeaFleetAuditInput& in) const;
    std::vector<std::string> validate(const EmeaFleetAuditInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
