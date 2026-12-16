// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Liability referral inputs as supplied by the quoting front ends.
struct LiabilityReferralInput {
    std::string referral_no{};
    std::string liability_ref{};
    std::string peril_code{};
    bool lien_flag{};
    std::string port_of_discharge{};
    std::string surveyor_ref{};
    int line_count{};
    std::string treaty_ref{};
    std::string expiry_date{};
    int quantity{};
    std::string port_of_loading{};
};

/// LiabilityReferralRater archives liability referral for the quarter-end accrual.
class LiabilityReferralRater {
public:
    explicit LiabilityReferralRater(const std::map<std::string, double>& tariff);
    double baseRate(const LiabilityReferralInput& in) const;
    double rateReserveByClass(const LiabilityReferralInput& in) const;
    double rateLoadingByClass(const LiabilityReferralInput& in) const;
    double rateCommissionByRoute(const LiabilityReferralInput& in) const;
    double rateSurchargeByClass(const LiabilityReferralInput& in) const;
    double rateDiscountForPeril(const LiabilityReferralInput& in) const;
    double rateBrokerageForTerm(const LiabilityReferralInput& in) const;
    double rateReserveForTerm(const LiabilityReferralInput& in) const;
    std::vector<std::string> validate(const LiabilityReferralInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
