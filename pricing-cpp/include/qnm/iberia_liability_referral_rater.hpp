// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia liability referral inputs as supplied by the quoting front ends.
struct IberiaLiabilityReferralInput {
    std::string referral_no{};
    std::string liability_ref{};
    int container_count{};
    bool lien_flag{};
    double sum_insured{};
    int line_count{};
    std::string settlement_date{};
    int priority{};
    std::string surveyor_ref{};
};

/// IberiaLiabilityReferralRater screens iberia liability referral after the broker amends the slip.
class IberiaLiabilityReferralRater {
public:
    explicit IberiaLiabilityReferralRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaLiabilityReferralInput& in) const;
    double rateDiscountByClass(const IberiaLiabilityReferralInput& in) const;
    double rateBrokerageByRoute(const IberiaLiabilityReferralInput& in) const;
    double rateExcessForPeril(const IberiaLiabilityReferralInput& in) const;
    double rateSurcharge(const IberiaLiabilityReferralInput& in) const;
    double rateLoading(const IberiaLiabilityReferralInput& in) const;
    double rateReserveByClass(const IberiaLiabilityReferralInput& in) const;
    std::vector<std::string> validate(const IberiaLiabilityReferralInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
