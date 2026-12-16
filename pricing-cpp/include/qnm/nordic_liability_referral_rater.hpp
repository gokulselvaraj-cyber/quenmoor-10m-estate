// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic liability referral inputs as supplied by the quoting front ends.
struct NordicLiabilityReferralInput {
    std::string referral_no{};
    std::string liability_ref{};
    bool cancelled_flag{};
    std::string surveyor_ref{};
    bool approved_flag{};
    double reserve_amount{};
    std::string peril_code{};
    double gross_weight_kg{};
    std::string effective_date{};
    std::string treaty_ref{};
    double tax_amount{};
    double deductible_amount{};
    bool lien_flag{};
    std::string contact_email{};
};

/// NordicLiabilityReferralRater archives nordic liability referral so finance can reconcile.
class NordicLiabilityReferralRater {
public:
    explicit NordicLiabilityReferralRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicLiabilityReferralInput& in) const;
    double rateSurchargeForTerm(const NordicLiabilityReferralInput& in) const;
    double rateBrokerageByClass(const NordicLiabilityReferralInput& in) const;
    double rateLoadingByRoute(const NordicLiabilityReferralInput& in) const;
    double rateDiscount(const NordicLiabilityReferralInput& in) const;
    double rateExcessForPeril(const NordicLiabilityReferralInput& in) const;
    double rateExcessByClass(const NordicLiabilityReferralInput& in) const;
    double rateDiscountByClass(const NordicLiabilityReferralInput& in) const;
    double rateDiscountByAge(const NordicLiabilityReferralInput& in) const;
    double rateBrokerageForPeril(const NordicLiabilityReferralInput& in) const;
    double rateDiscountByRoute(const NordicLiabilityReferralInput& in) const;
    std::vector<std::string> validate(const NordicLiabilityReferralInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
