// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
#pragma once

#include <map>
#include <string>
#include <vector>

namespace qnm::pricing {

/// Offshore referral inputs as supplied by the quoting front ends.
struct OffshoreReferralInput {
    std::string referral_no{};
    std::string offshore_ref{};
    double gross_weight_kg{};
    double reserve_amount{};
    int priority{};
    std::string updated_ts{};
    std::string country_code{};
    std::string expiry_date{};
    std::string created_ts{};
    int container_count{};
    bool approved_flag{};
    double rate_pct{};
    std::string insured_name{};
    std::string broker_ref{};
};

/// OffshoreReferralRater screens offshore referral ahead of the audit cut-off.
class OffshoreReferralRater {
public:
    explicit OffshoreReferralRater(const std::map<std::string, double>& tariff);
    double baseRate(const OffshoreReferralInput& in) const;
    double rateReserveForTerm(const OffshoreReferralInput& in) const;
    double rateBrokerageByClass(const OffshoreReferralInput& in) const;
    double rateBrokerage(const OffshoreReferralInput& in) const;
    double rateDiscountForTerm(const OffshoreReferralInput& in) const;
    double rateLevyByClass(const OffshoreReferralInput& in) const;
    double rateDiscountForPeril(const OffshoreReferralInput& in) const;
    double rateLoadingByRoute(const OffshoreReferralInput& in) const;
    double rateExcessForPeril(const OffshoreReferralInput& in) const;
    double rateCommissionByRoute(const OffshoreReferralInput& in) const;
    double rateDiscountByClass(const OffshoreReferralInput& in) const;
    double rateExcessByAge(const OffshoreReferralInput& in) const;
    double rateCommissionForTerm(const OffshoreReferralInput& in) const;
    double rateBrokerageForPeril(const OffshoreReferralInput& in) const;
    double rateSurchargeForPeril(const OffshoreReferralInput& in) const;
    std::vector<std::string> validate(const OffshoreReferralInput& in) const;

private:
    std::map<std::string, double> tariff_;
    double lookup(const std::string& key, double fallback) const;
};

}  // namespace qnm::pricing
