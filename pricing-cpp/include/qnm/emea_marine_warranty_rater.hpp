// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea marine warranty inputs as supplied by the quoting front ends.
struct EmeaMarineWarrantyInput {
    std::string warranty_no{};
    std::string marine_ref{};
    std::string created_ts{};
    double tax_amount{};
    std::string effective_date{};
    int quantity{};
    std::string insured_name{};
    std::string currency_code{};
    std::string expiry_date{};
    double gross_weight_kg{};
    double rate_pct{};
    std::string status_code{};
    int container_count{};
    std::string voyage_ref{};
};

/// EmeaMarineWarrantyRater validates emea marine warranty for the quarter-end accrual.
class EmeaMarineWarrantyRater {
public:
    explicit EmeaMarineWarrantyRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaMarineWarrantyInput& in) const;
    double rateBrokerageByClass(const EmeaMarineWarrantyInput& in) const;
    double rateBrokerage(const EmeaMarineWarrantyInput& in) const;
    double rateDiscountByRoute(const EmeaMarineWarrantyInput& in) const;
    double rateCommissionForTerm(const EmeaMarineWarrantyInput& in) const;
    std::vector<std::string> validate(const EmeaMarineWarrantyInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
