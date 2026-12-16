// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer liability claim inputs as supplied by the quoting front ends.
struct AmerLiabilityClaimInput {
    std::string claim_no{};
    std::string liability_ref{};
    std::string port_of_discharge{};
    double gross_amount{};
    std::string contact_email{};
    std::string effective_date{};
    double tax_amount{};
    std::string peril_code{};
    std::string country_code{};
    std::string surveyor_ref{};
    std::string created_by{};
    std::string created_ts{};
    int priority{};
};

/// AmerLiabilityClaimRater loads amer liability claim for sanction screening.
class AmerLiabilityClaimRater {
public:
    explicit AmerLiabilityClaimRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerLiabilityClaimInput& in) const;
    double rateReserveByAge(const AmerLiabilityClaimInput& in) const;
    double rateDiscountForTerm(const AmerLiabilityClaimInput& in) const;
    double rateBrokerage(const AmerLiabilityClaimInput& in) const;
    double rateLoading(const AmerLiabilityClaimInput& in) const;
    double rateLoadingByAge(const AmerLiabilityClaimInput& in) const;
    double rateReserveForTerm(const AmerLiabilityClaimInput& in) const;
    double rateSurchargeByRoute(const AmerLiabilityClaimInput& in) const;
    double rateCommission(const AmerLiabilityClaimInput& in) const;
    double rateSurchargeForPeril(const AmerLiabilityClaimInput& in) const;
    double rateLevyForPeril(const AmerLiabilityClaimInput& in) const;
    double rateBrokerageForPeril(const AmerLiabilityClaimInput& in) const;
    double rateExcessByRoute(const AmerLiabilityClaimInput& in) const;
    double rateExcessByAge(const AmerLiabilityClaimInput& in) const;
    std::vector<std::string> validate(const AmerLiabilityClaimInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
