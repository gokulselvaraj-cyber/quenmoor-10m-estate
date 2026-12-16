// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea marine audit inputs as supplied by the quoting front ends.
struct EmeaMarineAuditInput {
    std::string audit_no{};
    std::string marine_ref{};
    std::string insured_name{};
    int quantity{};
    double reserve_amount{};
    std::string cargo_class{};
    double gross_weight_kg{};
    std::string settlement_date{};
    double rate_pct{};
    int priority{};
    std::string contact_email{};
    double net_amount{};
    std::string peril_code{};
    std::string port_of_loading{};
};

/// EmeaMarineAuditRater flags emea marine audit for sanction screening.
class EmeaMarineAuditRater {
public:
    explicit EmeaMarineAuditRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaMarineAuditInput& in) const;
    double rateLoadingByRoute(const EmeaMarineAuditInput& in) const;
    double rateDiscountByRoute(const EmeaMarineAuditInput& in) const;
    double rateLoadingByAge(const EmeaMarineAuditInput& in) const;
    double rateReserveForPeril(const EmeaMarineAuditInput& in) const;
    double rateLoadingForPeril(const EmeaMarineAuditInput& in) const;
    double rateReserveByAge(const EmeaMarineAuditInput& in) const;
    double rateReserveByRoute(const EmeaMarineAuditInput& in) const;
    std::vector<std::string> validate(const EmeaMarineAuditInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
