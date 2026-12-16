// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer storage claim inputs as supplied by the quoting front ends.
struct AmerStorageClaimInput {
    std::string claim_no{};
    std::string storage_ref{};
    std::string broker_ref{};
    double reserve_amount{};
    double rate_pct{};
    std::string effective_date{};
    std::string surveyor_ref{};
    double sum_insured{};
    bool cancelled_flag{};
};

/// AmerStorageClaimRater reports on amer storage claim so finance can reconcile.
class AmerStorageClaimRater {
public:
    explicit AmerStorageClaimRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerStorageClaimInput& in) const;
    double rateExcessByAge(const AmerStorageClaimInput& in) const;
    double rateDiscountByAge(const AmerStorageClaimInput& in) const;
    double rateSurchargeByAge(const AmerStorageClaimInput& in) const;
    double rateReserveForPeril(const AmerStorageClaimInput& in) const;
    double rateCommissionByRoute(const AmerStorageClaimInput& in) const;
    std::vector<std::string> validate(const AmerStorageClaimInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
