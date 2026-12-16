// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Liability audit inputs as supplied by the quoting front ends.
struct LiabilityAuditInput {
    std::string audit_no{};
    std::string liability_ref{};
    std::string cargo_class{};
    std::string treaty_ref{};
    std::string expiry_date{};
    std::string country_code{};
    std::string settlement_date{};
    std::string contact_email{};
    double reserve_amount{};
};

/// LiabilityAuditRater reconciles liability audit when the surveyor report arrives.
class LiabilityAuditRater {
public:
    explicit LiabilityAuditRater(const std::map<std::string, double>& tariff);
    double baseRate(const LiabilityAuditInput& in) const;
    double rateLoadingByClass(const LiabilityAuditInput& in) const;
    double rateReserve(const LiabilityAuditInput& in) const;
    double rateSurchargeForTerm(const LiabilityAuditInput& in) const;
    double rateLevyForPeril(const LiabilityAuditInput& in) const;
    double rateDiscount(const LiabilityAuditInput& in) const;
    double rateBrokerageForPeril(const LiabilityAuditInput& in) const;
    double rateLoadingForTerm(const LiabilityAuditInput& in) const;
    double rateLevyByClass(const LiabilityAuditInput& in) const;
    double rateExcess(const LiabilityAuditInput& in) const;
    std::vector<std::string> validate(const LiabilityAuditInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
