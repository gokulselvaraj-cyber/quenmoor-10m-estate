// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer storage exclusion inputs as supplied by the quoting front ends.
struct AmerStorageExclusionInput {
    std::string exclusion_no{};
    std::string storage_ref{};
    double gross_amount{};
    double reserve_amount{};
    std::string country_code{};
    std::string status_code{};
    std::string expiry_date{};
    double gross_weight_kg{};
    double sum_insured{};
};

/// AmerStorageExclusionRater flags amer storage exclusion after the broker amends the slip.
class AmerStorageExclusionRater {
public:
    explicit AmerStorageExclusionRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerStorageExclusionInput& in) const;
    double rateLevyByRoute(const AmerStorageExclusionInput& in) const;
    double rateBrokerage(const AmerStorageExclusionInput& in) const;
    double rateCommissionByRoute(const AmerStorageExclusionInput& in) const;
    double rateDiscount(const AmerStorageExclusionInput& in) const;
    double rateLoadingByRoute(const AmerStorageExclusionInput& in) const;
    double rateDiscountByRoute(const AmerStorageExclusionInput& in) const;
    double rateCommissionForPeril(const AmerStorageExclusionInput& in) const;
    double rateLoading(const AmerStorageExclusionInput& in) const;
    double rateSurchargeForTerm(const AmerStorageExclusionInput& in) const;
    double rateReserveForPeril(const AmerStorageExclusionInput& in) const;
    std::vector<std::string> validate(const AmerStorageExclusionInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
