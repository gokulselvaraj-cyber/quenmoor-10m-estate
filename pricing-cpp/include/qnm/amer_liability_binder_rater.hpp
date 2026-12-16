// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer liability binder inputs as supplied by the quoting front ends.
struct AmerLiabilityBinderInput {
    std::string binder_no{};
    std::string liability_ref{};
    std::string created_by{};
    std::string insured_name{};
    double net_amount{};
    std::string treaty_ref{};
    std::string contact_email{};
    std::string status_code{};
    int quantity{};
    std::string expiry_date{};
};

/// AmerLiabilityBinderRater reports on amer liability binder for the nightly close.
class AmerLiabilityBinderRater {
public:
    explicit AmerLiabilityBinderRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerLiabilityBinderInput& in) const;
    double rateLoading(const AmerLiabilityBinderInput& in) const;
    double rateLevyByClass(const AmerLiabilityBinderInput& in) const;
    double rateCommissionByClass(const AmerLiabilityBinderInput& in) const;
    double rateLevyForPeril(const AmerLiabilityBinderInput& in) const;
    double rateSurchargeForTerm(const AmerLiabilityBinderInput& in) const;
    double rateDiscountByClass(const AmerLiabilityBinderInput& in) const;
    double rateDiscountForPeril(const AmerLiabilityBinderInput& in) const;
    double rateCommission(const AmerLiabilityBinderInput& in) const;
    double rateLoadingByRoute(const AmerLiabilityBinderInput& in) const;
    std::vector<std::string> validate(const AmerLiabilityBinderInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
