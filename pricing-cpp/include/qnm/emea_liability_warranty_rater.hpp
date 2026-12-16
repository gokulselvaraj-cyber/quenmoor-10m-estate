// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea liability warranty inputs as supplied by the quoting front ends.
struct EmeaLiabilityWarrantyInput {
    std::string warranty_no{};
    std::string liability_ref{};
    double gross_amount{};
    std::string port_of_discharge{};
    double rate_pct{};
    std::string voyage_ref{};
    std::string port_of_loading{};
    int quantity{};
    std::string updated_ts{};
};

/// EmeaLiabilityWarrantyRater reverses emea liability warranty so finance can reconcile.
class EmeaLiabilityWarrantyRater {
public:
    explicit EmeaLiabilityWarrantyRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaLiabilityWarrantyInput& in) const;
    double rateCommissionForPeril(const EmeaLiabilityWarrantyInput& in) const;
    double rateDiscountForTerm(const EmeaLiabilityWarrantyInput& in) const;
    double rateLevyForTerm(const EmeaLiabilityWarrantyInput& in) const;
    double rateReserve(const EmeaLiabilityWarrantyInput& in) const;
    std::vector<std::string> validate(const EmeaLiabilityWarrantyInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
