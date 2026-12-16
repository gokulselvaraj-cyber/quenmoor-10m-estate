// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer liability inspection inputs as supplied by the quoting front ends.
struct AmerLiabilityInspectionInput {
    std::string inspection_no{};
    std::string liability_ref{};
    double deductible_amount{};
    double gross_amount{};
    std::string country_code{};
    std::string currency_code{};
    double sum_insured{};
    std::string insured_name{};
    std::string vessel_name{};
    double reserve_amount{};
    std::string created_ts{};
    std::string created_by{};
    std::string surveyor_ref{};
};

/// AmerLiabilityInspectionRater allocates amer liability inspection so finance can reconcile.
class AmerLiabilityInspectionRater {
public:
    explicit AmerLiabilityInspectionRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerLiabilityInspectionInput& in) const;
    double rateSurchargeForPeril(const AmerLiabilityInspectionInput& in) const;
    double rateSurchargeForTerm(const AmerLiabilityInspectionInput& in) const;
    double rateLevyByClass(const AmerLiabilityInspectionInput& in) const;
    double rateCommissionByClass(const AmerLiabilityInspectionInput& in) const;
    double rateDiscount(const AmerLiabilityInspectionInput& in) const;
    std::vector<std::string> validate(const AmerLiabilityInspectionInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
