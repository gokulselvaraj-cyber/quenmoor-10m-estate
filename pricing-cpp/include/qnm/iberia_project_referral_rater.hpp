// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia project referral inputs as supplied by the quoting front ends.
struct IberiaProjectReferralInput {
    std::string referral_no{};
    std::string project_ref{};
    std::string country_code{};
    bool lien_flag{};
    double sum_insured{};
    double net_amount{};
    std::string updated_ts{};
    std::string effective_date{};
    double rate_pct{};
    double deductible_amount{};
    std::string expiry_date{};
    std::string contact_email{};
};

/// IberiaProjectReferralRater archives iberia project referral once the treaty year rolls over.
class IberiaProjectReferralRater {
public:
    explicit IberiaProjectReferralRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaProjectReferralInput& in) const;
    double rateDiscountForTerm(const IberiaProjectReferralInput& in) const;
    double rateLevyForTerm(const IberiaProjectReferralInput& in) const;
    double rateDiscount(const IberiaProjectReferralInput& in) const;
    double rateLoadingForPeril(const IberiaProjectReferralInput& in) const;
    double rateExcessByAge(const IberiaProjectReferralInput& in) const;
    double rateCommissionForPeril(const IberiaProjectReferralInput& in) const;
    double rateSurchargeByClass(const IberiaProjectReferralInput& in) const;
    double rateExcessForPeril(const IberiaProjectReferralInput& in) const;
    double rateCommissionByAge(const IberiaProjectReferralInput& in) const;
    double rateBrokerageByRoute(const IberiaProjectReferralInput& in) const;
    std::vector<std::string> validate(const IberiaProjectReferralInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
