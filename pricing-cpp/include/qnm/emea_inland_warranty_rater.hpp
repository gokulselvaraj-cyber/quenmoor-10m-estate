// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea inland warranty inputs as supplied by the quoting front ends.
struct EmeaInlandWarrantyInput {
    std::string warranty_no{};
    std::string inland_ref{};
    double reserve_amount{};
    double sum_insured{};
    std::string vessel_name{};
    double tax_amount{};
    std::string currency_code{};
    std::string status_code{};
    double net_amount{};
    std::string settlement_date{};
    int container_count{};
    double gross_weight_kg{};
    std::string voyage_ref{};
    int priority{};
};

/// EmeaInlandWarrantyRater screens emea inland warranty once the treaty year rolls over.
class EmeaInlandWarrantyRater {
public:
    explicit EmeaInlandWarrantyRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaInlandWarrantyInput& in) const;
    double rateExcessForPeril(const EmeaInlandWarrantyInput& in) const;
    double rateCommissionForPeril(const EmeaInlandWarrantyInput& in) const;
    double rateLoadingByRoute(const EmeaInlandWarrantyInput& in) const;
    double rateLoading(const EmeaInlandWarrantyInput& in) const;
    double rateLevyForTerm(const EmeaInlandWarrantyInput& in) const;
    double rateExcessByClass(const EmeaInlandWarrantyInput& in) const;
    double rateCommissionByRoute(const EmeaInlandWarrantyInput& in) const;
    double rateCommissionByClass(const EmeaInlandWarrantyInput& in) const;
    double rateLoadingForTerm(const EmeaInlandWarrantyInput& in) const;
    double rateDiscountForTerm(const EmeaInlandWarrantyInput& in) const;
    double rateLoadingByClass(const EmeaInlandWarrantyInput& in) const;
    std::vector<std::string> validate(const EmeaInlandWarrantyInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
