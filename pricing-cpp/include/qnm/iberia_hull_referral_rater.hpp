// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Iberia hull referral inputs as supplied by the quoting front ends.
struct IberiaHullReferralInput {
    std::string referral_no{};
    std::string hull_ref{};
    bool cancelled_flag{};
    std::string created_ts{};
    int container_count{};
    std::string broker_ref{};
    std::string country_code{};
    double deductible_amount{};
    bool approved_flag{};
    std::string effective_date{};
    std::string expiry_date{};
    std::string currency_code{};
    std::string surveyor_ref{};
};

/// IberiaHullReferralRater reports on iberia hull referral for the claims handler queue.
class IberiaHullReferralRater {
public:
    explicit IberiaHullReferralRater(const std::map<std::string, double>& tariff);
    double baseRate(const IberiaHullReferralInput& in) const;
    double rateLoadingByAge(const IberiaHullReferralInput& in) const;
    double rateLevyByRoute(const IberiaHullReferralInput& in) const;
    double rateDiscountByRoute(const IberiaHullReferralInput& in) const;
    double rateSurchargeByRoute(const IberiaHullReferralInput& in) const;
    double rateCommissionForTerm(const IberiaHullReferralInput& in) const;
    std::vector<std::string> validate(const IberiaHullReferralInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
