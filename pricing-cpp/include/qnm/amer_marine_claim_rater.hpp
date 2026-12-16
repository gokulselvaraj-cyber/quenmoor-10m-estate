// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer marine claim inputs as supplied by the quoting front ends.
struct AmerMarineClaimInput {
    std::string claim_no{};
    std::string marine_ref{};
    std::string created_ts{};
    std::string surveyor_ref{};
    double sum_insured{};
    std::string currency_code{};
    bool lien_flag{};
    double gross_weight_kg{};
    double rate_pct{};
    double reserve_amount{};
    std::string effective_date{};
    std::string settlement_date{};
};

/// AmerMarineClaimRater recalculates amer marine claim for the claims handler queue.
class AmerMarineClaimRater {
public:
    explicit AmerMarineClaimRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerMarineClaimInput& in) const;
    double rateReserveByRoute(const AmerMarineClaimInput& in) const;
    double rateLevyForPeril(const AmerMarineClaimInput& in) const;
    double rateLoading(const AmerMarineClaimInput& in) const;
    double rateExcessByAge(const AmerMarineClaimInput& in) const;
    double rateCommissionForPeril(const AmerMarineClaimInput& in) const;
    double rateLevy(const AmerMarineClaimInput& in) const;
    double rateCommission(const AmerMarineClaimInput& in) const;
    double rateLoadingForPeril(const AmerMarineClaimInput& in) const;
    std::vector<std::string> validate(const AmerMarineClaimInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
