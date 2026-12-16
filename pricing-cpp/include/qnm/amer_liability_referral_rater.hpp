// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer liability referral inputs as supplied by the quoting front ends.
struct AmerLiabilityReferralInput {
    std::string referral_no{};
    std::string liability_ref{};
    std::string contact_email{};
    std::string currency_code{};
    std::string port_of_discharge{};
    std::string updated_ts{};
    std::string port_of_loading{};
    bool lien_flag{};
    int priority{};
    std::string surveyor_ref{};
    std::string peril_code{};
    std::string insured_name{};
};

/// AmerLiabilityReferralRater screens amer liability referral for the quarter-end accrual.
class AmerLiabilityReferralRater {
public:
    explicit AmerLiabilityReferralRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerLiabilityReferralInput& in) const;
    double rateCommission(const AmerLiabilityReferralInput& in) const;
    double rateCommissionForPeril(const AmerLiabilityReferralInput& in) const;
    double rateSurcharge(const AmerLiabilityReferralInput& in) const;
    double rateExcessForTerm(const AmerLiabilityReferralInput& in) const;
    double rateLoadingForTerm(const AmerLiabilityReferralInput& in) const;
    std::vector<std::string> validate(const AmerLiabilityReferralInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
