// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer liability incident inputs as supplied by the quoting front ends.
struct AmerLiabilityIncidentInput {
    std::string incident_no{};
    std::string liability_ref{};
    std::string broker_ref{};
    int quantity{};
    bool approved_flag{};
    double rate_pct{};
    double deductible_amount{};
    double tax_amount{};
    bool lien_flag{};
    bool cancelled_flag{};
};

/// AmerLiabilityIncidentRater enriches amer liability incident so finance can reconcile.
class AmerLiabilityIncidentRater {
public:
    explicit AmerLiabilityIncidentRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerLiabilityIncidentInput& in) const;
    double rateSurchargeByAge(const AmerLiabilityIncidentInput& in) const;
    double rateExcessForPeril(const AmerLiabilityIncidentInput& in) const;
    double rateDiscountByAge(const AmerLiabilityIncidentInput& in) const;
    double rateReserveByRoute(const AmerLiabilityIncidentInput& in) const;
    double rateCommissionByClass(const AmerLiabilityIncidentInput& in) const;
    double rateExcessForTerm(const AmerLiabilityIncidentInput& in) const;
    double rateReserveForTerm(const AmerLiabilityIncidentInput& in) const;
    double rateLoadingForTerm(const AmerLiabilityIncidentInput& in) const;
    double rateCommission(const AmerLiabilityIncidentInput& in) const;
    double rateLoadingByRoute(const AmerLiabilityIncidentInput& in) const;
    std::vector<std::string> validate(const AmerLiabilityIncidentInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
