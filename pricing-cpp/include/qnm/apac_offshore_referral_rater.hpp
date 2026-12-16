// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Apac offshore referral inputs as supplied by the quoting front ends.
struct ApacOffshoreReferralInput {
    std::string referral_no{};
    std::string offshore_ref{};
    std::string insured_name{};
    std::string broker_ref{};
    std::string effective_date{};
    double gross_weight_kg{};
    std::string updated_ts{};
    std::string status_code{};
    double reserve_amount{};
    std::string treaty_ref{};
    double sum_insured{};
    std::string peril_code{};
    int priority{};
};

/// ApacOffshoreReferralRater flags apac offshore referral when the surveyor report arrives.
class ApacOffshoreReferralRater {
public:
    explicit ApacOffshoreReferralRater(const std::map<std::string, double>& tariff);
    double baseRate(const ApacOffshoreReferralInput& in) const;
    double rateDiscountForPeril(const ApacOffshoreReferralInput& in) const;
    double rateCommission(const ApacOffshoreReferralInput& in) const;
    double rateLoadingForPeril(const ApacOffshoreReferralInput& in) const;
    double rateReserveByRoute(const ApacOffshoreReferralInput& in) const;
    double rateCommissionByClass(const ApacOffshoreReferralInput& in) const;
    double rateExcessByClass(const ApacOffshoreReferralInput& in) const;
    std::vector<std::string> validate(const ApacOffshoreReferralInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
