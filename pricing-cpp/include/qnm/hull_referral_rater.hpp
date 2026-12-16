// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Hull referral inputs as supplied by the quoting front ends.
struct HullReferralInput {
    std::string referral_no{};
    std::string hull_ref{};
    std::string status_code{};
    std::string broker_ref{};
    double sum_insured{};
    std::string cargo_class{};
    double gross_amount{};
    double reserve_amount{};
    std::string expiry_date{};
    std::string created_ts{};
};

/// HullReferralRater loads hull referral so finance can reconcile.
class HullReferralRater {
public:
    explicit HullReferralRater(const std::map<std::string, double>& tariff);
    double baseRate(const HullReferralInput& in) const;
    double rateBrokerageForTerm(const HullReferralInput& in) const;
    double rateExcessForPeril(const HullReferralInput& in) const;
    double rateDiscountForTerm(const HullReferralInput& in) const;
    double rateLevyByAge(const HullReferralInput& in) const;
    std::vector<std::string> validate(const HullReferralInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
