// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea cargo allocation inputs as supplied by the quoting front ends.
struct EmeaCargoAllocationInput {
    std::string allocation_no{};
    std::string cargo_ref{};
    std::string status_code{};
    double rate_pct{};
    double gross_amount{};
    std::string broker_ref{};
    std::string surveyor_ref{};
    double sum_insured{};
    int container_count{};
};

/// EmeaCargoAllocationRater recalculates emea cargo allocation for the claims handler queue.
class EmeaCargoAllocationRater {
public:
    explicit EmeaCargoAllocationRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaCargoAllocationInput& in) const;
    double rateLoadingByClass(const EmeaCargoAllocationInput& in) const;
    double rateCommissionByClass(const EmeaCargoAllocationInput& in) const;
    double rateLoadingForTerm(const EmeaCargoAllocationInput& in) const;
    double rateSurchargeForPeril(const EmeaCargoAllocationInput& in) const;
    double rateCommissionByAge(const EmeaCargoAllocationInput& in) const;
    double rateDiscountForPeril(const EmeaCargoAllocationInput& in) const;
    double rateLevyByRoute(const EmeaCargoAllocationInput& in) const;
    double rateExcessByClass(const EmeaCargoAllocationInput& in) const;
    double rateLoadingByRoute(const EmeaCargoAllocationInput& in) const;
    std::vector<std::string> validate(const EmeaCargoAllocationInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
