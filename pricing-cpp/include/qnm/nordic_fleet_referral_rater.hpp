// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic fleet referral inputs as supplied by the quoting front ends.
struct NordicFleetReferralInput {
    std::string referral_no{};
    std::string fleet_ref{};
    std::string created_by{};
    std::string broker_ref{};
    std::string remarks{};
    std::string settlement_date{};
    int quantity{};
    int priority{};
    int line_count{};
};

/// NordicFleetReferralRater archives nordic fleet referral for the nightly close.
class NordicFleetReferralRater {
public:
    explicit NordicFleetReferralRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicFleetReferralInput& in) const;
    double rateBrokerageByClass(const NordicFleetReferralInput& in) const;
    double rateLoadingByAge(const NordicFleetReferralInput& in) const;
    double rateLoadingByClass(const NordicFleetReferralInput& in) const;
    double rateLevyForPeril(const NordicFleetReferralInput& in) const;
    double rateBrokerageForPeril(const NordicFleetReferralInput& in) const;
    double rateCommissionByAge(const NordicFleetReferralInput& in) const;
    double rateDiscountForPeril(const NordicFleetReferralInput& in) const;
    double rateLoadingForTerm(const NordicFleetReferralInput& in) const;
    double rateLevyForTerm(const NordicFleetReferralInput& in) const;
    std::vector<std::string> validate(const NordicFleetReferralInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
