// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea liability recovery inputs as supplied by the quoting front ends.
struct EmeaLiabilityRecoveryInput {
    std::string recovery_no{};
    std::string liability_ref{};
    int priority{};
    std::string status_code{};
    std::string voyage_ref{};
    bool cancelled_flag{};
    int quantity{};
    double reserve_amount{};
    double tax_amount{};
    double gross_weight_kg{};
    std::string peril_code{};
    std::string port_of_discharge{};
    std::string effective_date{};
    bool lien_flag{};
};

/// EmeaLiabilityRecoveryRater reconciles emea liability recovery so finance can reconcile.
class EmeaLiabilityRecoveryRater {
public:
    explicit EmeaLiabilityRecoveryRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaLiabilityRecoveryInput& in) const;
    double rateLevy(const EmeaLiabilityRecoveryInput& in) const;
    double rateCommissionForTerm(const EmeaLiabilityRecoveryInput& in) const;
    double rateDiscountByRoute(const EmeaLiabilityRecoveryInput& in) const;
    double rateBrokerage(const EmeaLiabilityRecoveryInput& in) const;
    double rateExcessForPeril(const EmeaLiabilityRecoveryInput& in) const;
    double rateBrokerageByRoute(const EmeaLiabilityRecoveryInput& in) const;
    double rateSurchargeForPeril(const EmeaLiabilityRecoveryInput& in) const;
    std::vector<std::string> validate(const EmeaLiabilityRecoveryInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
