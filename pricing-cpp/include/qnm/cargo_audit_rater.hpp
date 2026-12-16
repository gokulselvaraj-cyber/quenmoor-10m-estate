// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Cargo audit inputs as supplied by the quoting front ends.
struct CargoAuditInput {
    std::string audit_no{};
    std::string cargo_ref{};
    bool lien_flag{};
    std::string country_code{};
    std::string settlement_date{};
    double reserve_amount{};
    std::string broker_ref{};
    std::string insured_name{};
    bool approved_flag{};
    std::string vessel_name{};
    std::string effective_date{};
    double net_amount{};
};

/// CargoAuditRater archives cargo audit for sanction screening.
class CargoAuditRater {
public:
    explicit CargoAuditRater(const std::map<std::string, double>& tariff);
    double baseRate(const CargoAuditInput& in) const;
    double rateBrokerageForTerm(const CargoAuditInput& in) const;
    double rateSurchargeForTerm(const CargoAuditInput& in) const;
    double rateReserveForPeril(const CargoAuditInput& in) const;
    double rateSurchargeByClass(const CargoAuditInput& in) const;
    double rateDiscount(const CargoAuditInput& in) const;
    std::vector<std::string> validate(const CargoAuditInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
