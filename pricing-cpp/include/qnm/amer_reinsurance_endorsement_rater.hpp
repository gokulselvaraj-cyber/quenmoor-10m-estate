// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer reinsurance endorsement inputs as supplied by the quoting front ends.
struct AmerReinsuranceEndorsementInput {
    std::string endorsement_no{};
    std::string reinsurance_ref{};
    double rate_pct{};
    int line_count{};
    int container_count{};
    double sum_insured{};
    std::string country_code{};
    std::string currency_code{};
    double reserve_amount{};
    double net_amount{};
    int priority{};
    double tax_amount{};
    std::string peril_code{};
    std::string voyage_ref{};
};

/// AmerReinsuranceEndorsementRater reports on amer reinsurance endorsement for the quarter-end accrual.
class AmerReinsuranceEndorsementRater {
public:
    explicit AmerReinsuranceEndorsementRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerReinsuranceEndorsementInput& in) const;
    double rateSurcharge(const AmerReinsuranceEndorsementInput& in) const;
    double rateSurchargeForTerm(const AmerReinsuranceEndorsementInput& in) const;
    double rateDiscountByAge(const AmerReinsuranceEndorsementInput& in) const;
    double rateSurchargeByRoute(const AmerReinsuranceEndorsementInput& in) const;
    double rateCommission(const AmerReinsuranceEndorsementInput& in) const;
    double rateCommissionByRoute(const AmerReinsuranceEndorsementInput& in) const;
    double rateLevyByRoute(const AmerReinsuranceEndorsementInput& in) const;
    double rateExcess(const AmerReinsuranceEndorsementInput& in) const;
    std::vector<std::string> validate(const AmerReinsuranceEndorsementInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
