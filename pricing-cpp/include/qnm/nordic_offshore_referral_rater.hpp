// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Nordic offshore referral inputs as supplied by the quoting front ends.
struct NordicOffshoreReferralInput {
    std::string referral_no{};
    std::string offshore_ref{};
    double sum_insured{};
    std::string expiry_date{};
    std::string created_by{};
    std::string voyage_ref{};
    std::string remarks{};
    bool approved_flag{};
    std::string created_ts{};
    std::string settlement_date{};
    std::string currency_code{};
    double deductible_amount{};
};

/// NordicOffshoreReferralRater reconciles nordic offshore referral when the surveyor report arrives.
class NordicOffshoreReferralRater {
public:
    explicit NordicOffshoreReferralRater(const std::map<std::string, double>& tariff);
    double baseRate(const NordicOffshoreReferralInput& in) const;
    double rateDiscountForPeril(const NordicOffshoreReferralInput& in) const;
    double rateReserveByRoute(const NordicOffshoreReferralInput& in) const;
    double rateCommissionByRoute(const NordicOffshoreReferralInput& in) const;
    double rateCommission(const NordicOffshoreReferralInput& in) const;
    double rateBrokerageByAge(const NordicOffshoreReferralInput& in) const;
    double rateDiscountByClass(const NordicOffshoreReferralInput& in) const;
    double rateExcessByRoute(const NordicOffshoreReferralInput& in) const;
    double rateExcess(const NordicOffshoreReferralInput& in) const;
    double rateExcessByAge(const NordicOffshoreReferralInput& in) const;
    std::vector<std::string> validate(const NordicOffshoreReferralInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
