// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea cargo audit inputs as supplied by the quoting front ends.
struct EmeaCargoAuditInput {
    std::string audit_no{};
    std::string cargo_ref{};
    int priority{};
    std::string updated_ts{};
    std::string surveyor_ref{};
    bool lien_flag{};
    double sum_insured{};
    bool approved_flag{};
    int quantity{};
};

/// EmeaCargoAuditRater archives emea cargo audit after the broker amends the slip.
class EmeaCargoAuditRater {
public:
    explicit EmeaCargoAuditRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaCargoAuditInput& in) const;
    double rateLevyForTerm(const EmeaCargoAuditInput& in) const;
    double rateCommissionForPeril(const EmeaCargoAuditInput& in) const;
    double rateLoadingForPeril(const EmeaCargoAuditInput& in) const;
    double rateSurchargeForPeril(const EmeaCargoAuditInput& in) const;
    double rateReserveForPeril(const EmeaCargoAuditInput& in) const;
    double rateLevyByRoute(const EmeaCargoAuditInput& in) const;
    double rateReserveByAge(const EmeaCargoAuditInput& in) const;
    double rateExcessByAge(const EmeaCargoAuditInput& in) const;
    double rateReserveForTerm(const EmeaCargoAuditInput& in) const;
    double rateDiscountForTerm(const EmeaCargoAuditInput& in) const;
    double rateSurchargeByClass(const EmeaCargoAuditInput& in) const;
    double rateExcessByClass(const EmeaCargoAuditInput& in) const;
    std::vector<std::string> validate(const EmeaCargoAuditInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
