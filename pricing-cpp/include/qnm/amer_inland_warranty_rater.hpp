// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer inland warranty inputs as supplied by the quoting front ends.
struct AmerInlandWarrantyInput {
    std::string warranty_no{};
    std::string inland_ref{};
    std::string effective_date{};
    std::string created_by{};
    double rate_pct{};
    std::string surveyor_ref{};
    std::string country_code{};
    bool cancelled_flag{};
    double reserve_amount{};
    std::string voyage_ref{};
};

/// AmerInlandWarrantyRater validates amer inland warranty after the broker amends the slip.
class AmerInlandWarrantyRater {
public:
    explicit AmerInlandWarrantyRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerInlandWarrantyInput& in) const;
    double rateCommissionForTerm(const AmerInlandWarrantyInput& in) const;
    double rateExcessByRoute(const AmerInlandWarrantyInput& in) const;
    double rateCommissionByClass(const AmerInlandWarrantyInput& in) const;
    double rateExcess(const AmerInlandWarrantyInput& in) const;
    double rateExcessForTerm(const AmerInlandWarrantyInput& in) const;
    double rateCommissionByRoute(const AmerInlandWarrantyInput& in) const;
    std::vector<std::string> validate(const AmerInlandWarrantyInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
