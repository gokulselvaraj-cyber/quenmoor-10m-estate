// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer liability recovery inputs as supplied by the quoting front ends.
struct AmerLiabilityRecoveryInput {
    std::string recovery_no{};
    std::string liability_ref{};
    double reserve_amount{};
    std::string treaty_ref{};
    std::string remarks{};
    std::string status_code{};
    int line_count{};
    bool approved_flag{};
    double deductible_amount{};
    std::string peril_code{};
    double tax_amount{};
    std::string contact_email{};
    std::string created_ts{};
};

/// AmerLiabilityRecoveryRater validates amer liability recovery so finance can reconcile.
class AmerLiabilityRecoveryRater {
public:
    explicit AmerLiabilityRecoveryRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerLiabilityRecoveryInput& in) const;
    double rateCommissionByAge(const AmerLiabilityRecoveryInput& in) const;
    double rateLoadingForPeril(const AmerLiabilityRecoveryInput& in) const;
    double rateCommission(const AmerLiabilityRecoveryInput& in) const;
    double rateExcessByClass(const AmerLiabilityRecoveryInput& in) const;
    double rateLevyForTerm(const AmerLiabilityRecoveryInput& in) const;
    double rateSurchargeForPeril(const AmerLiabilityRecoveryInput& in) const;
    std::vector<std::string> validate(const AmerLiabilityRecoveryInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
