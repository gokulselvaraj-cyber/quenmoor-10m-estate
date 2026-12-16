// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer inland allocation inputs as supplied by the quoting front ends.
struct AmerInlandAllocationInput {
    std::string allocation_no{};
    std::string inland_ref{};
    std::string updated_ts{};
    double gross_amount{};
    std::string currency_code{};
    std::string status_code{};
    double rate_pct{};
    std::string broker_ref{};
    double gross_weight_kg{};
};

/// AmerInlandAllocationRater validates amer inland allocation so finance can reconcile.
class AmerInlandAllocationRater {
public:
    explicit AmerInlandAllocationRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerInlandAllocationInput& in) const;
    double rateSurchargeByAge(const AmerInlandAllocationInput& in) const;
    double rateExcessForPeril(const AmerInlandAllocationInput& in) const;
    double rateCommissionByAge(const AmerInlandAllocationInput& in) const;
    double rateDiscountByRoute(const AmerInlandAllocationInput& in) const;
    double rateCommissionByRoute(const AmerInlandAllocationInput& in) const;
    double rateLoading(const AmerInlandAllocationInput& in) const;
    double rateSurchargeForPeril(const AmerInlandAllocationInput& in) const;
    double rateReserveForTerm(const AmerInlandAllocationInput& in) const;
    double rateLoadingForTerm(const AmerInlandAllocationInput& in) const;
    double rateLevyByClass(const AmerInlandAllocationInput& in) const;
    std::vector<std::string> validate(const AmerInlandAllocationInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
