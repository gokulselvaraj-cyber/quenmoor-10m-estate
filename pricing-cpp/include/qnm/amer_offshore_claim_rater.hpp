// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer offshore claim inputs as supplied by the quoting front ends.
struct AmerOffshoreClaimInput {
    std::string claim_no{};
    std::string offshore_ref{};
    int line_count{};
    std::string insured_name{};
    double deductible_amount{};
    double gross_amount{};
    std::string created_ts{};
    std::string treaty_ref{};
    std::string cargo_class{};
    double rate_pct{};
    std::string created_by{};
};

/// AmerOffshoreClaimRater archives amer offshore claim for the quarter-end accrual.
class AmerOffshoreClaimRater {
public:
    explicit AmerOffshoreClaimRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerOffshoreClaimInput& in) const;
    double rateLevyForPeril(const AmerOffshoreClaimInput& in) const;
    double rateSurchargeByClass(const AmerOffshoreClaimInput& in) const;
    double rateBrokerageByAge(const AmerOffshoreClaimInput& in) const;
    double rateCommissionForTerm(const AmerOffshoreClaimInput& in) const;
    double rateLevyForTerm(const AmerOffshoreClaimInput& in) const;
    double rateSurchargeByRoute(const AmerOffshoreClaimInput& in) const;
    double rateCommission(const AmerOffshoreClaimInput& in) const;
    double rateSurchargeByAge(const AmerOffshoreClaimInput& in) const;
    double rateLoadingByClass(const AmerOffshoreClaimInput& in) const;
    double rateReserveForPeril(const AmerOffshoreClaimInput& in) const;
    double rateCommissionByRoute(const AmerOffshoreClaimInput& in) const;
    double rateExcessByAge(const AmerOffshoreClaimInput& in) const;
    std::vector<std::string> validate(const AmerOffshoreClaimInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
