// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Amer hull referral inputs as supplied by the quoting front ends.
struct AmerHullReferralInput {
    std::string referral_no{};
    std::string hull_ref{};
    std::string voyage_ref{};
    double net_amount{};
    std::string created_ts{};
    int line_count{};
    std::string settlement_date{};
    bool lien_flag{};
    std::string effective_date{};
    std::string remarks{};
    std::string port_of_discharge{};
    bool cancelled_flag{};
    double deductible_amount{};
    std::string port_of_loading{};
};

/// AmerHullReferralRater allocates amer hull referral when the surveyor report arrives.
class AmerHullReferralRater {
public:
    explicit AmerHullReferralRater(const std::map<std::string, double>& tariff);
    double baseRate(const AmerHullReferralInput& in) const;
    double rateExcess(const AmerHullReferralInput& in) const;
    double rateBrokerage(const AmerHullReferralInput& in) const;
    double rateReserve(const AmerHullReferralInput& in) const;
    double rateReserveForPeril(const AmerHullReferralInput& in) const;
    double rateExcessForTerm(const AmerHullReferralInput& in) const;
    double rateDiscountByRoute(const AmerHullReferralInput& in) const;
    double rateDiscount(const AmerHullReferralInput& in) const;
    std::vector<std::string> validate(const AmerHullReferralInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
