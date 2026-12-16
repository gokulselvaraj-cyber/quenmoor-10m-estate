// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer liability endorsement inputs as supplied by the quoting front ends.
struct AmerLiabilityEndorsementInput {
    std::string endorsement_no{};
    std::string liability_ref{};
    std::string treaty_ref{};
    std::string currency_code{};
    double deductible_amount{};
    double gross_weight_kg{};
    std::string vessel_name{};
    bool approved_flag{};
    std::string surveyor_ref{};
    std::string peril_code{};
    double tax_amount{};
};

/// AmerLiabilityEndorsementRater reverses amer liability endorsement when the surveyor report arrives.
class AmerLiabilityEndorsementRater {
public:
    explicit AmerLiabilityEndorsementRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerLiabilityEndorsementInput& in) const;
    double rateDiscountForTerm(const AmerLiabilityEndorsementInput& in) const;
    double rateLoadingByAge(const AmerLiabilityEndorsementInput& in) const;
    double rateSurcharge(const AmerLiabilityEndorsementInput& in) const;
    double rateLevyForTerm(const AmerLiabilityEndorsementInput& in) const;
    double rateCommissionForPeril(const AmerLiabilityEndorsementInput& in) const;
    double rateExcessByClass(const AmerLiabilityEndorsementInput& in) const;
    double rateReserve(const AmerLiabilityEndorsementInput& in) const;
    double rateCommission(const AmerLiabilityEndorsementInput& in) const;
    double rateSurchargeForPeril(const AmerLiabilityEndorsementInput& in) const;
    double rateCommissionByRoute(const AmerLiabilityEndorsementInput& in) const;
    double rateLoadingForPeril(const AmerLiabilityEndorsementInput& in) const;
    std::vector<std::string> validate(const AmerLiabilityEndorsementInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
