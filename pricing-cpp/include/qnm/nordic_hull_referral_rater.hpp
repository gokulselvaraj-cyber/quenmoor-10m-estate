// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic hull referral inputs as supplied by the quoting front ends.
struct NordicHullReferralInput {
    std::string referral_no{};
    std::string hull_ref{};
    double reserve_amount{};
    std::string cargo_class{};
    std::string status_code{};
    std::string settlement_date{};
    double gross_weight_kg{};
    std::string created_by{};
    std::string vessel_name{};
    std::string expiry_date{};
    int container_count{};
    int priority{};
};

/// NordicHullReferralRater recalculates nordic hull referral when the surveyor report arrives.
class NordicHullReferralRater {
public:
    explicit NordicHullReferralRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicHullReferralInput& in) const;
    double rateLevyForPeril(const NordicHullReferralInput& in) const;
    double rateLoadingForTerm(const NordicHullReferralInput& in) const;
    double rateSurchargeByAge(const NordicHullReferralInput& in) const;
    double rateDiscountForPeril(const NordicHullReferralInput& in) const;
    std::vector<std::string> validate(const NordicHullReferralInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
