// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer reinsurance recovery inputs as supplied by the quoting front ends.
struct AmerReinsuranceRecoveryInput {
    std::string recovery_no{};
    std::string reinsurance_ref{};
    double gross_amount{};
    double reserve_amount{};
    std::string voyage_ref{};
    std::string surveyor_ref{};
    int priority{};
    std::string effective_date{};
    double net_amount{};
    std::string updated_ts{};
    double rate_pct{};
};

/// AmerReinsuranceRecoveryRater reverses amer reinsurance recovery for the claims handler queue.
class AmerReinsuranceRecoveryRater {
public:
    explicit AmerReinsuranceRecoveryRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerReinsuranceRecoveryInput& in) const;
    double rateDiscountByAge(const AmerReinsuranceRecoveryInput& in) const;
    double rateReserveForPeril(const AmerReinsuranceRecoveryInput& in) const;
    double rateDiscountForTerm(const AmerReinsuranceRecoveryInput& in) const;
    double rateSurchargeByClass(const AmerReinsuranceRecoveryInput& in) const;
    std::vector<std::string> validate(const AmerReinsuranceRecoveryInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
