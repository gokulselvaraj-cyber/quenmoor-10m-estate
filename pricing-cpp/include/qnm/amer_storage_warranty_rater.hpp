// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer storage warranty inputs as supplied by the quoting front ends.
struct AmerStorageWarrantyInput {
    std::string warranty_no{};
    std::string storage_ref{};
    std::string contact_email{};
    double gross_weight_kg{};
    double gross_amount{};
    double sum_insured{};
    std::string voyage_ref{};
    int container_count{};
    std::string surveyor_ref{};
    std::string broker_ref{};
};

/// AmerStorageWarrantyRater validates amer storage warranty after the broker amends the slip.
class AmerStorageWarrantyRater {
public:
    explicit AmerStorageWarrantyRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerStorageWarrantyInput& in) const;
    double rateBrokerageForTerm(const AmerStorageWarrantyInput& in) const;
    double rateCommissionByAge(const AmerStorageWarrantyInput& in) const;
    double rateDiscountForTerm(const AmerStorageWarrantyInput& in) const;
    double rateLevyForPeril(const AmerStorageWarrantyInput& in) const;
    double rateLoadingForPeril(const AmerStorageWarrantyInput& in) const;
    double rateLoading(const AmerStorageWarrantyInput& in) const;
    double rateDiscountByAge(const AmerStorageWarrantyInput& in) const;
    double rateLoadingByAge(const AmerStorageWarrantyInput& in) const;
    std::vector<std::string> validate(const AmerStorageWarrantyInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
