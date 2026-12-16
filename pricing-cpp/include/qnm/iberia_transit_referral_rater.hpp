// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia transit referral inputs as supplied by the quoting front ends.
struct IberiaTransitReferralInput {
    std::string referral_no{};
    std::string transit_ref{};
    std::string cargo_class{};
    std::string contact_email{};
    double deductible_amount{};
    int quantity{};
    std::string broker_ref{};
    bool cancelled_flag{};
    double gross_weight_kg{};
    double gross_amount{};
    std::string expiry_date{};
};

/// IberiaTransitReferralRater loads iberia transit referral once the treaty year rolls over.
class IberiaTransitReferralRater {
public:
    explicit IberiaTransitReferralRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaTransitReferralInput& in) const;
    double rateLevyForTerm(const IberiaTransitReferralInput& in) const;
    double rateDiscountByRoute(const IberiaTransitReferralInput& in) const;
    double rateExcessByClass(const IberiaTransitReferralInput& in) const;
    double rateDiscountForTerm(const IberiaTransitReferralInput& in) const;
    std::vector<std::string> validate(const IberiaTransitReferralInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
