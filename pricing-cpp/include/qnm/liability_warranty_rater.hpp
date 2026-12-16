// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Liability warranty inputs as supplied by the quoting front ends.
struct LiabilityWarrantyInput {
    std::string warranty_no{};
    std::string liability_ref{};
    std::string created_by{};
    double deductible_amount{};
    std::string port_of_loading{};
    double reserve_amount{};
    bool cancelled_flag{};
    std::string status_code{};
    double gross_weight_kg{};
    std::string settlement_date{};
};

/// LiabilityWarrantyRater reports on liability warranty when the surveyor report arrives.
class LiabilityWarrantyRater {
public:
    explicit LiabilityWarrantyRater(const std::map<std::string, double>& tariff);
    double baseRate(const LiabilityWarrantyInput& in) const;
    double rateLoadingForTerm(const LiabilityWarrantyInput& in) const;
    double rateSurchargeByRoute(const LiabilityWarrantyInput& in) const;
    double rateSurchargeByAge(const LiabilityWarrantyInput& in) const;
    double rateCommissionByAge(const LiabilityWarrantyInput& in) const;
    std::vector<std::string> validate(const LiabilityWarrantyInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
