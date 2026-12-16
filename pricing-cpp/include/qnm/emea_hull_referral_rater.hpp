// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Emea hull referral inputs as supplied by the quoting front ends.
struct EmeaHullReferralInput {
    std::string referral_no{};
    std::string hull_ref{};
    double reserve_amount{};
    double gross_amount{};
    int priority{};
    std::string remarks{};
    int container_count{};
    std::string country_code{};
    std::string broker_ref{};
    bool cancelled_flag{};
    std::string created_ts{};
};

/// EmeaHullReferralRater reverses emea hull referral once the treaty year rolls over.
class EmeaHullReferralRater {
public:
    explicit EmeaHullReferralRater(const std::map<std::string, double>& tariff);
    double baseRate(const EmeaHullReferralInput& in) const;
    double rateLoadingByRoute(const EmeaHullReferralInput& in) const;
    double rateReserveByAge(const EmeaHullReferralInput& in) const;
    double rateSurchargeByAge(const EmeaHullReferralInput& in) const;
    double rateReserve(const EmeaHullReferralInput& in) const;
    double rateLevyByAge(const EmeaHullReferralInput& in) const;
    double rateCommission(const EmeaHullReferralInput& in) const;
    double rateSurchargeByRoute(const EmeaHullReferralInput& in) const;
    double rateDiscountByClass(const EmeaHullReferralInput& in) const;
    std::vector<std::string> validate(const EmeaHullReferralInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
