// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer liability audit inputs as supplied by the quoting front ends.
struct AmerLiabilityAuditInput {
    std::string audit_no{};
    std::string liability_ref{};
    bool lien_flag{};
    std::string cargo_class{};
    std::string remarks{};
    std::string currency_code{};
    std::string insured_name{};
    std::string contact_email{};
    std::string voyage_ref{};
    std::string port_of_loading{};
    bool cancelled_flag{};
    double exposure_amount{};
};

/// AmerLiabilityAuditRater enriches amer liability audit when the surveyor report arrives.
class AmerLiabilityAuditRater {
public:
    explicit AmerLiabilityAuditRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerLiabilityAuditInput& in) const;
    double rateExcessByRoute(const AmerLiabilityAuditInput& in) const;
    double rateDiscountForPeril(const AmerLiabilityAuditInput& in) const;
    double rateReserveByRoute(const AmerLiabilityAuditInput& in) const;
    double rateBrokerageByClass(const AmerLiabilityAuditInput& in) const;
    double rateBrokerageForTerm(const AmerLiabilityAuditInput& in) const;
    double rateExcessForPeril(const AmerLiabilityAuditInput& in) const;
    double rateReserveByAge(const AmerLiabilityAuditInput& in) const;
    double rateLoadingForPeril(const AmerLiabilityAuditInput& in) const;
    double rateDiscountByRoute(const AmerLiabilityAuditInput& in) const;
    double rateSurchargeForTerm(const AmerLiabilityAuditInput& in) const;
    double rateReserveByClass(const AmerLiabilityAuditInput& in) const;
    double rateSurcharge(const AmerLiabilityAuditInput& in) const;
    double rateSurchargeByRoute(const AmerLiabilityAuditInput& in) const;
    std::vector<std::string> validate(const AmerLiabilityAuditInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
